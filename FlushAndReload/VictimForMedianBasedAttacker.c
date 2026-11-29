#include <windows.h>
#include <stdio.h>
#include <string.h>

#define BUF_SIZE 2
char szName[] = "MyFileMappingObject";
char szMsg[BUF_SIZE] = "1";

int main()
{
   HANDLE hMapFile;
   char* pBuf;

   hMapFile = CreateFileMapping(
                 INVALID_HANDLE_VALUE,    // use paging file
                 NULL,                    // default security
                 PAGE_READWRITE,          // read/write access
                 0,                       // maximum object size (high-order DWORD)
                 BUF_SIZE,                // maximum object size (low-order DWORD)
                 szName);                 // name of mapping object

   if (hMapFile == NULL){
      printf("Could not create file mapping object (%d).\n", GetLastError());
      return 1;
   }
   pBuf = (char*) MapViewOfFile(hMapFile,   // handle to map object
                     FILE_MAP_ALL_ACCESS,   // read/write permission
                     0,
                     0,
                     BUF_SIZE);

   if (pBuf == NULL){
        printf("Could not map view of file (%d).\n", GetLastError());
        CloseHandle(hMapFile);
        return 1;
    }

    long long readingInt = 0;
    volatile const char* target = (volatile const char*) pBuf;
    int checksum = 0;


    while(1){
        
        char read_char = 0;
        printf("\n\n\nFor reading data, enter 'R'\nFor reading data for extended time, enter 'ER'\nFor writing data, enter 'W X' where X is between 0 to 9\nFor writing data for extended time, enter 'EW' and numbers from 0 to 9 are written alternatively for extended period of time\nEnter X to exit\nEnter your command : ");

        scanf(" %c", &read_char);
        if(read_char=='R'){
            char a = *target-'0';
            checksum ^= a;
            printf("- Read value %d", a);
        }

        else if(read_char=='W'){
            //scanf(" %c", &read_char); // Reading the empty space
            int write_value = 0;
            scanf("%d", &write_value);
            if(write_value<0 || write_value>9){
                printf("- Wrong value entered. Please check entered value again!");
                continue;
            }
            szMsg[0] = '0' + write_value;
            CopyMemory((void *)pBuf, szMsg, ((strlen(szMsg)+1) * sizeof(char)));
            printf("- Value %d written to memory!", write_value);
        }

        else if(read_char=='E'){
            scanf(" %c", &read_char);
            if(read_char=='R'){
                char a;
                for(int i=0; i<1000; i++){
                    a = *target-'0';
                    checksum ^= a;
                }
                printf("- Read value %d 1000 times", a);
            }
            else if(read_char=='W'){
                for(int write_value = 0; write_value<1000; write_value++){
                    szMsg[0] = '0' + write_value%10;
                    CopyMemory((void *)pBuf, szMsg, ((strlen(szMsg)+1) * sizeof(char)));
                }
                printf("- Memory written 1000 times!");
            }
            else{
                printf("- Unknown command!");
            }
        }

        else if(read_char=='X'){
            printf("- Exitting...");
            break;
        }

        else{
            printf("- Unknown command!");
        }

        /*char a = *target;
        checksum ^= a;
        readingInt++;
        if(readingInt%2000==0){
            printf("- ");
            Sleep(1000);
            //readingInt = 1;
            printf("%lld\n", readingInt/2000);
        }*/
    }

   UnmapViewOfFile(pBuf);
   CloseHandle(hMapFile);
   return 0;
}