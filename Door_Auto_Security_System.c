#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#define Sleep(ms) usleep((ms) * 1000)
#endif

#define MAX_DOORS 5
#define MAX_ATTEMPTS 5
#define CODES_FILE "door_codes.txt"
#define LOG_FILE "security_log.txt"
#define ROTATION_INTERVAL_SECONDS (48 * 3600) 

int loadDoorCodes(int codes[], int maxDoors);
int hideCode();
void logAttempt(const char *fullName, const char *title, int roomNumber, int code, const char *status);
int generateRandomCode();
void generateNewPasscodes(int codes[], int maxDoors, time_t currentTime);
void convertToUpper(char *str);

int main()
{
    int doorCodes[MAX_DOORS];
    int doorNumber = 0;
    int enteredCode = 0;
    int doorCodeAttempts = 0;
    int doorNumberAttempts = 0;
    int titleAttempts = 0;
    char fullName[50];
    char title[10];

    if (!loadDoorCodes(doorCodes, MAX_DOORS)) {
        printf("Exiting system due to missing or invalid passcode file.\n");
        return 1;
    }


    printf("===============================\n");
    printf("|     SECURITY DOOR SYSTEM     |\n");
    printf("===============================\n");


    printf("\nPlease Enter Your Full Name: ");
    if(fgets(fullName, sizeof(fullName), stdin) != NULL){
        fullName[strcspn(fullName, "\n")] = 0;
        convertToUpper(fullName);
    }
    if(strlen(fullName) == 0){
    printf("Name cannot be empty. Exiting System!!!\n");
    return 0;
}

    while(titleAttempts < MAX_ATTEMPTS){
          printf("\nPlease Enter Your Title(Mr/Mrs/Miss/Dr/Prof/Mam/Sir): ");
          scanf("%9s", title);
          convertToUpper(title);

       if(strcmp(title, "MR") == 0 || strcmp(title, "MISS") == 0 ||
          strcmp(title, "MRS") == 0 || strcmp(title, "DR") == 0 ||
          strcmp(title, "PROF") == 0 || strcmp(title, "MAM") == 0 ||
          strcmp(title, "SIR") == 0){

          printf("\nGuest Details Verified: %s %s ", title, fullName);
          break;
          }

        else{
          titleAttempts++;
          printf("\nAttempts Remaining: %d", MAX_ATTEMPTS - titleAttempts);
        }
    }

    if(titleAttempts == MAX_ATTEMPTS){
        printf("\nMaximum Attempts reached.");
        for(int i = 5; i > 0; i--){
            printf("\n\nSystem Exiting in : %d", i);
            Sleep(1000);
        }

        printf("\n\nThank You. Goodbye!!!\n");
        return 0;

    }

    while(doorNumberAttempts < MAX_ATTEMPTS){
        printf("\nPlease Enter The Door Number (1-%d): ", MAX_DOORS);
        if(scanf(" %d", &doorNumber) != 1 ||doorNumber < 1 || doorNumber > MAX_DOORS){
            doorNumberAttempts++;
            printf("\nInvalid door number. Attempts remaining: %d", MAX_ATTEMPTS - doorNumberAttempts);
            while(getchar() != '\n');
        }

    else{
        printf("\nThank You %s %s. Valid Door Number Entered. ", title, fullName);
        break;
        }
    }

    if(doorNumberAttempts == MAX_ATTEMPTS){
        printf("\nMaximum Attempts Reached. Access blocked. \n");
        for(int i = 5; i > 0; i--){
        printf("\n\nSystem Exiting in : %d", i);
        Sleep(1000);
        }
        printf("\n\nThank You. Goodbye!!!");
        return 0;
    }

    doorNumber--;

    while(doorCodeAttempts < MAX_ATTEMPTS){
          printf("\n5-Digit Code Required for Room %d: ", doorNumber + 1);

          enteredCode = hideCode();

        if (enteredCode == -1) {
            doorCodeAttempts++;
            printf("Attempts Remaining: %d\n",
            MAX_ATTEMPTS - doorCodeAttempts);
        continue;
}

        if(doorCodes[doorNumber] == enteredCode){
            logAttempt(fullName, title, doorNumber + 1, enteredCode, "SUCCESS");

            printf("\n=================\n");
            printf("ACCESS GRANTED.\n");
            printf("DOOR UNLOCKED\n");
            printf("WELCOME...");
            printf("\n=================\n");
            printf("\nVisitor: %s %s", title, fullName);
            printf("\nRoom Number: %d", doorNumber + 1);
            break;
        }
        else{
            doorCodeAttempts++;

            logAttempt(fullName, title, doorNumber + 1, enteredCode, "FAILED");

            printf("\nInvalid Code. Access Denied.\nPlease Enter A Valid 5-digits Code: ");
            printf("\nAttempts Remaining: %d", MAX_ATTEMPTS - doorCodeAttempts);

            if(doorCodeAttempts < MAX_ATTEMPTS){
                int penaltySeconds = doorCodeAttempts * 2;
                    printf("\nPlease wait %d seconds before trying again...\n", penaltySeconds);
                    Sleep(penaltySeconds * 1000);
            }
        }
    }

    if(doorCodeAttempts == MAX_ATTEMPTS){
        printf("\nMaximum Attempts Reached!!!\nAccess blocked. ");
        for(int i = MAX_ATTEMPTS; i > 0; i--){
            printf("\n\nSystem Exiting in : %d", i);
            Sleep(1500);

        }
         printf("\n\nThank You. Goodbye!!!\n");
    }
    return 0;
}

int loadDoorCodes(int codes[], int maxDoors) {
    FILE *file = fopen(CODES_FILE, "r");
    time_t lastUpdated = 0;
    time_t now = time(NULL);
    
    if (file == NULL) {
        printf("\n[Notice: Creating new passcodes file...!]\n");
        generateNewPasscodes(codes, maxDoors, now);
        return 1;
    }
    
    if(fscanf(file, "%ld", &lastUpdated) != 1){
        fclose(file);
        generateNewPasscodes(codes, maxDoors, now);
        return 1;
    }

    int count = 0;
    while (count < maxDoors && fscanf(file, "%d", &codes[count]) == 1){
        count++;
    }

    fclose(file);

    if (difftime(now, lastUpdated) >= ROTATION_INTERVAL_SECONDS || count < maxDoors){
        generateNewPasscodes(codes, maxDoors, now);
        
    }

    return 1;
}

int hideCode(){
    char codeStr[10];
    int i = 0;
    char ch;

    while(1){
        ch = _getch();
        if(ch == 13){
            codeStr[i] = '\0';
            break;
        }
        else if(ch == 8){
            if(i > 0){
                i--;
                printf("\b \b");
            }
        }
        else if(isdigit(ch) && i < 5){
            codeStr[i++] = ch;
            printf("*");
        }
    }
    printf("\n");


       if (i != 5) {
           printf("Code must contain exactly 5 digits.\n");
    return -1;
   }

return atoi(codeStr);
}

void logAttempt(const char *fullName, const char *title, int roomNumber, int code, const char *status){
    FILE *logFile = fopen(LOG_FILE, "a");
    if(logFile == NULL){
        printf("\n[Error: Unable to open log file!]\n");
        return;
    }

    time_t rawTime;
    struct tm *timeInfo;
    char timeBuffer[30];

    time(&rawTime);
    timeInfo = localtime(&rawTime);

    strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);

    fprintf(logFile, "[%s] User: %s %s | Room: %d | Code Attempted: %d | Status: %s\n", timeBuffer, title, fullName, roomNumber, code, status);

    fclose(logFile);
}



int generateRandomCode(){
    return (rand() % 90000) + 10000;
}

void generateNewPasscodes(int codes[], int maxDoors, time_t currentTime){
    FILE *file = fopen(CODES_FILE, "w");
    if (file == NULL) {
        printf("\n[ERROR: Failed to update passcodes file!]\n");
        return;
    }

    fprintf(file, "%ld\n", (long)currentTime);

    srand((unsigned int)currentTime);

    for (int i = 0; i < maxDoors; i++) {

    int uniqueCode;
    int duplicate;

    do {
        uniqueCode = generateRandomCode();
        duplicate = 0;

        for (int j = 0; j < i; j++) {
            if (codes[j] == uniqueCode) {
                duplicate = 1;
                break;
            }
        }

    } while (duplicate);

    codes[i] = uniqueCode;
    fprintf(file, "%d\n", codes[i]);
}

    fclose(file);
    printf("\n=======================================");
    printf("\nSECURITY NOTICE!!!");
    printf("\nDoor Passcodes have been rotated.");
    printf("\nNew passwords are valid for 48 hourss\n");
    printf("\n=======================================\n");
}

void convertToUpper(char *str){
    for(int i = 0; str[i]; i++){
        str[i] = toupper((unsigned char)str[i]);
    }
}
