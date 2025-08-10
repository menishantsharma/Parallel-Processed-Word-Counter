#include<stdio.h>
#include<fcntl.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>
#include<time.h>
#include<sys/wait.h>

#define BUFFER_SIZE 1024

int main(int argc, char * argv[]) {
    if(argc!=2) {
        write(1, "USAGE: command <number_of_process>\n",36);
        return 0;
    }

    time_t start_time, end_time;
    time(&start_time);

    int n = atoi(argv[1]);
    int fd = open("bigdata.txt", O_RDONLY);

    if(fd < 0) {
        printf("Unable to open the file bigdata.txt\n");
        return 0;
    }

    int total_bytes = lseek(fd, 0, SEEK_END);
    lseek(fd,0, SEEK_SET);
    int bytes_per_process = total_bytes/n;
    close(fd);

    int p[n][2];
    for(int i=0; i<n; i++) if(pipe(p[i])<0) return 0;

    for(int i=0; i<n; i++) {
        int pid;
        if((pid=fork()) == 0) {
            char buffer[BUFFER_SIZE];
            read(p[i][0], buffer, BUFFER_SIZE);
            int start, offset;
            sscanf(buffer,"%d,%d", &start, &offset);

            int fd = open("bigdata.txt", O_RDONLY);

            if(fd < 0) {
                printf("Unable to open the file bigdata.txt\n");
                return 0;
            }

            lseek(fd, start, SEEK_SET);
            char *content = (char*)malloc(sizeof(char)*offset*2);
            int cnt = read(fd, content,offset);
            close(fd);
            content[cnt+1]='\0';

            char* token = strtok(content, " -,$./");
            
            int count[5] = {0};

            while(token!=NULL) {
                if(strcasecmp(token, "the") == 0) count[0]++;
                else if(strcasecmp(token, "of") == 0) count[1]++;
                else if(strcasecmp(token, "and") == 0) count[2]++;
                else if(strcasecmp(token, "a") == 0) count[3]++;
                else if(strcasecmp(token, "to") == 0) count[4]++;
                token = strtok(NULL, " ");
            }

            cnt = sprintf(buffer,"%d,%d,%d,%d,%d", count[0], count[1], count[2], count[3], count[4]);
            write(p[i][1], buffer, cnt+1);
            free(content);
            exit(0);
        }

        else if(pid<0) {
            printf("Error while creating child process\n");
            return 0;
        }

        else {
            char buffer[BUFFER_SIZE];
            int cnt;

            if(i!=n-1) cnt = sprintf(buffer,"%d,%d",i*bytes_per_process, bytes_per_process);
            else cnt = sprintf(buffer,"%d,%d",i*bytes_per_process, bytes_per_process+total_bytes%bytes_per_process);
            
            
            write(p[i][1], buffer, cnt+1);
        }
    }

    int total_count[5] = {0};
    for(int i=0; i<n; i++) {
        wait(NULL);
        char buffer[BUFFER_SIZE];
        read(p[i][0], buffer, BUFFER_SIZE);
        int count[5];
        sscanf(buffer, "%d,%d,%d,%d,%d", &count[0], &count[1], &count[2], &count[3], &count[4]);

        for(int i=0; i<5; i++) total_count[i]+=count[i];
    }

    printf("the: %d\n", total_count[0]);
    printf("of: %d\n", total_count[1]);
    printf("and: %d\n", total_count[2]);
    printf("a: %d\n", total_count[3]);
    printf("to: %d\n", total_count[4]);
    
    time(&end_time);

    double elapsed_time = difftime(end_time, start_time);
    printf("Computation time: %2f seconds\n", elapsed_time);

    return 0;
}