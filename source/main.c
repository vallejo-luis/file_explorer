#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
	DIR *entry_dir = NULL;
	struct dirent *dir_ent = NULL;
	struct stat buffer = { 0 };
	int entry_fd = { 0 };

	if (argc != 2){
		printf("Not entry directory provided\n");
		return EXIT_FAILURE;
	}

	if ((entry_dir = opendir(argv[1])) == NULL ||
			(entry_fd = dirfd(entry_dir)) < 0){
		printf("Can't open the entry directory\n");
		return EXIT_FAILURE;
	}

	while ((dir_ent = readdir(entry_dir)) != NULL){
		if((fstatat(entry_fd, dir_ent->d_name, &buffer, 0)) != 0){
			printf("Error reading the file: %s\n", dir_ent->d_name);
			continue;
		}
		printf("%d    %ld    %s\n", buffer.st_mode, buffer.st_size,
				dir_ent->d_name);
	}
	closedir(entry_dir);
	return EXIT_SUCCESS;
}
