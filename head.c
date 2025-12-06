#include "types.h"
#include "stat.h"
#include "user.h"

char buf[512];

void
head(int fd, int max_lines)
{
  int n, i;
  int lines_count = 0;

  // Read from file descriptor in chunks
  while((n = read(fd, buf, sizeof(buf))) > 0){
    for(i = 0; i < n; i++){
      // Stop if we have printed the required number of lines
      if(lines_count >= max_lines)
        return;

      // Print character to Standard Output (1)
      printf(1, "%c", buf[i]);

      // Only increment line count on a newline character
      // This logic ensures lines > 512 bytes are treated as one line
      if(buf[i] == '\n'){
        lines_count++;
      }
    }
  }
  
  if(n < 0){
    printf(1, "head: read error\n");
    exit();
  }
}

int
main(int argc, char *argv[])
{
  int i;
  int num_lines = 10; // Default is 10 lines
  int file_start_index = 0;
  
  for(i = 1; i < argc; i++){
    if(argv[i][0] == '-'){
      if(argv[i][1] == 'n'){
        if(i + 1 < argc){
          num_lines = atoi(argv[i+1]);
          i++;
        } else {
          printf(1, "head: option requires an argument -- n\n");
          exit();
        }
      } else {
        num_lines = atoi(&argv[i][1]); 
      }
    } else {
      // Found the first filename, stop parsing flags
      file_start_index = i;
      break;
    }
  }

  // --- 2. Execution Logic ---
  
  // Case A: Read from Standard Input (Piping or User Input)
  if(file_start_index == 0){
    head(0, num_lines);
  }
  // Case B: Read from Files
  else {
    int num_files = argc - file_start_index;
    
    for(i = file_start_index; i < argc; i++){
      // If multiple files, print separators and headers
      if(num_files > 1){
        // Print newline separator between files (but not before the first one)
        if(i > file_start_index){
           printf(1, "\n");
        }
        printf(1, "==> %s <==\n", argv[i]);
      }

      int fd = open(argv[i], 0);
      if(fd < 0){
        printf(1, "head: cannot open %s\n", argv[i]);
        exit();
      }

      head(fd, num_lines);
      close(fd);
    }
  }

  exit();
}