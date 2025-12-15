#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/inotify.h>

#define EVENT_SIZE (sizeof(struct inotify_event))
#define BUF_LEN    (1024 * (EVENT_SIZE * 16))

int main(){
    
    //1-st: initialize inotify
    int fd = inotify_init();
    if(fd < 0) {
        perror("Error during inotify init...");
        exit(EXIT_FAILURE);
    }

    // //2-nd: add a watch
    // //in this case add current dir
    int wd = inotify_add_watch(fd, ".", IN_ACCESS | IN_MODIFY);
    printf("Watching the current directory\n");

    // //3-rd: Read

    char buffer[BUF_LEN];

    while(1){

      int length = read(fd,buffer,BUF_LEN);  // The flow stops here waiting for kernel`s signal to wake up

      if(length < 0) {
        perror("Error while reading");
      }

      int i = 0 ;
      while(i < length){
          struct inotify_event *event = (struct inotify_event*) &buffer[i]; 

          if(event -> len){
            if(event->mask & IN_ACCESS)
              printf("File accesed: %s\n", event->name);
            if (event->mask & IN_MODIFY)
            printf("File modified: %s\n", event->name );  
          }
          i += EVENT_SIZE + (event->len);
      }
     }

     
    // Unreachable but for good practice...
    
    inotify_rm_watch(fd, wd);
    close(fd);
    return 0;
}


