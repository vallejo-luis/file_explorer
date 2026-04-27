#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <error.h>

/*
 * TODO
 * use readlinkat() for reading what links point at
 * migrate from fstatat to statx
 */

struct file_mode_data {
	char file_type;
	char owner_read_per;
	char owner_write_per;
	char owner_exec_per;
	char group_read_per;
	char group_write_per;
	char group_exec_per;
	char other_read_per;
	char other_write_per;
	char other_exec_per;
};

void populate_file_mode_data(struct file_mode_data *_);
int get_file_type(struct stat *buffer, struct file_mode_data *file_data);
void get_file_permissions(struct stat *buffer, struct file_mode_data *file_data);
void list_dir(DIR *entry_dir, int entry_fd, struct stat *stat_buffer,
		struct file_mode_data *mode_data, int *deep);

int main(int argc, char *argv[])
{
	DIR *entry_dir = NULL;
	struct stat stat_buffer = { };
	struct file_mode_data mode_data = { }; 
	int entry_fd = -1;
	int deep = 0;

	if (argc != 2) {
		printf("Not entry directory provided\n");
		return EXIT_FAILURE;
	}

	if ((entry_dir = opendir(argv[1])) == NULL ||
		(entry_fd = dirfd(entry_dir)) < 0) {
		perror(argv[0]);
		return EXIT_FAILURE;
	}

	list_dir(entry_dir,entry_fd ,&stat_buffer, &mode_data, &deep);

	return EXIT_SUCCESS;
}

void list_dir(DIR *entry_dir, int entry_fd, struct stat *stat_buffer,
		struct file_mode_data *mode_data, int *deep)
{
struct dirent *dir_ent = NULL;
while ((dir_ent = readdir(entry_dir)) != NULL) {
	if((fstatat(entry_fd, dir_ent->d_name, stat_buffer,
					AT_SYMLINK_NOFOLLOW)) != 0) {
		perror(dir_ent->d_name);
		continue;
	}

	if(dir_ent->d_name[0]== '.') continue;

	populate_file_mode_data(mode_data);
	int its_dir = get_file_type(stat_buffer, mode_data);
	get_file_permissions(stat_buffer, mode_data);

	for (int _ = *deep; _ > 0; _--) {
		printf("| ");
	}
	printf("%c%c%c%c%c%c%c%c%c%c    %ld    %s\n",
			mode_data->file_type,
			mode_data->owner_read_per,
			mode_data->owner_write_per,
			mode_data->owner_exec_per,
			mode_data->group_read_per,
			mode_data->group_write_per,
			mode_data->group_exec_per,
			mode_data->other_read_per,
			mode_data->other_write_per,
			mode_data->other_exec_per,
			stat_buffer->st_size, dir_ent->d_name);

	// recursive call
	if (its_dir && dir_ent->d_name[0] != '.') {
		int fd = openat(entry_fd, dir_ent->d_name, O_DIRECTORY);
		if (fd == -1) {
			perror(dir_ent->d_name);
			continue;
		}
		DIR *entr_dr = fdopendir(fd);
		if (entr_dr == NULL) {
			perror(dir_ent->d_name);
			continue;
		}
		*deep = *deep + 1;
		list_dir(entr_dr, fd, stat_buffer, mode_data, deep);
		close(fd);
		*deep = *deep - 1;
	}
}
closedir(entry_dir);
}

void populate_file_mode_data(struct file_mode_data *_)
{
	_->file_type = '?';
	_->owner_read_per = '-';
	_->owner_write_per = '-';
	_->owner_exec_per = '-';
	_->group_read_per = '-';
	_->group_write_per = '-';
	_->group_exec_per = '-';
	_->other_read_per = '-';
	_->other_write_per = '-';
	_->other_exec_per = '-';
}

int get_file_type(struct stat *buffer, struct file_mode_data *file_data)
{
	if (S_ISREG(buffer->st_mode)) {
		file_data->file_type = '-';
		return 0;
	} else if (S_ISDIR(buffer->st_mode)) {
		file_data->file_type = 'd';
		return 1;
	} else if (S_ISCHR(buffer->st_mode)) {
		file_data->file_type = 'c';
		return 0;
	} else if (S_ISBLK(buffer->st_mode)) {
		file_data->file_type = 'b';
		return 0;
	} else if (S_ISFIFO(buffer->st_mode)) {
		file_data->file_type = 'p';
		return 0;
	} else if (S_ISLNK(buffer->st_mode)) {
		file_data->file_type = 'l';
		return 0;
	} else if (S_ISSOCK(buffer->st_mode)) {
		file_data->file_type = 's';
		return 0;
	}
	return 0;
}

void get_file_permissions(struct stat *buffer, struct file_mode_data *file_data)
{
	// Get user permisions
	if ((buffer->st_mode & S_IRWXU) == S_IRWXU) {
		file_data->owner_read_per = 'r';
		file_data->owner_write_per = 'w';
		file_data->owner_exec_per = 'x';
	} else {
		if ((buffer->st_mode & S_IRUSR) == S_IRUSR)
			file_data->owner_read_per = 'r';
		if ((buffer->st_mode & S_IWUSR) == S_IWUSR)
			file_data->owner_write_per = 'w';
		if ((buffer->st_mode & S_IXUSR) == S_IXUSR)
			file_data->owner_exec_per = 'x';
	}
	// Get group permissions
	if ((buffer->st_mode & S_IRWXG) == S_IRWXG) {
		file_data->group_read_per = 'r';
		file_data->group_write_per = 'w';
		file_data->group_exec_per = 'x';
	} else {
		if ((buffer->st_mode & S_IRGRP) == S_IRGRP)
			file_data->group_read_per = 'r';
		if ((buffer->st_mode & S_IWGRP) == S_IWGRP)
			file_data->group_write_per = 'w';
		if ((buffer->st_mode & S_IXGRP) == S_IXGRP)
			file_data->group_exec_per = 'x';
	}
	// Get others permissions
	if ((buffer->st_mode & S_IRWXO) == S_IRWXO) {
		file_data->other_read_per = 'r';
		file_data->other_write_per = 'w';
		file_data->other_exec_per = 'x';
	} else {
		if ((buffer->st_mode & S_IROTH) == S_IROTH)
			file_data->other_read_per = 'r';
		if ((buffer->st_mode & S_IWOTH) == S_IWOTH)
			file_data->other_write_per = 'w';
		if ((buffer->st_mode & S_IXOTH) == S_IXOTH)
			file_data->other_exec_per = 'x';
	}
}
