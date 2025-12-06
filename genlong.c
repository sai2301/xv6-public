#include "types.h"
#include "user.h"

int
main(void)
{
  int i;
  
  // Print 1000 'A' characters without a newline
  for(i = 0; i < 1000; i++){
    printf(1, "A");
  }
  
  // End the long line
  printf(1, "\n");
  
  // Print a short second line to verify line counting
  printf(1, "Line2\n");
  
  exit();
}