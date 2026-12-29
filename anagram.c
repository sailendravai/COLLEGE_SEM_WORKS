#include <stdio.h>           //Standard Input and Output functions (e.g., printf(), scanf()).
#include <stdlib.h>        //Random number generation (rand(), srand()) (32767)
#include <string.h> 		//String operations (e.g., strlen(), strcpy(), strcmp()).
#include <time.h>			//To seed the random function using time(NULL).
#include <ctype.h>			//Used for character conversion 

#define MAX_WORDS 20
#define MAX_LENGTH 20
#define MAX_ATTEMPTS 5

// List of words for the game
const char *words[] = {
"adobe",  
"algorithm",  
"artificial",  
"bandwidth",  
"binary",    
"blockchain",  
"cache",  
"cloudcomputing",  
"compilation",  
"compiler",  
"computer",  
"configuration",  
"cryptography",  
"cybercrime",  
"cybersecurity",  
"datacenter",  
"database",  
"debugging",  
"decryption",  
"developer",  
"digitalization",  
"discord",  
"diskpartition",  
"elon musk",  
"emulation",  
"encryption",  
"facebook",  
"figma",  
"firmware",  
"firewall",  
"fragmentation",  
"frontend",  
"gateway",  
"gigabyte",  
"hardware",  
"instagram",  
"interface",  
"internet",  
"javascript",  
"linkedin",  
"machinelearning",  
"mainframe",  
"malware",  
"megabyte",  
"meta",  
"microprocessor",  
"microsoft",  
"motherboard",  
"multimedia",  
"multithreading",  
"networking",  
"openai",  
"optimization",  
"photoshop",  
"protocol",  
"python",  
"quantumcomputing",  
"router",  
"security",  
"simulation",  
"snapchat",  
"software",  
"source code",  
"spotify",  
"technology",  
"tesla",  
"topology",  
"virtualization",  
"workflow",  
"youtube",  
"zipfile"

};

// Function to scramble a word
// Uses Fisher-Yates Shuffle Algorithm

void scrambleWord(char *word) {
    int i, length = strlen(word);
    for (i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = word[i];
        word[i] = word[j];
        word[j] = temp;
    }
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    int i; // Declare the variable i
    for (i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    int i;
    srand(time(NULL));  // Initialize random seed

    printf("Welcome to the Anagram Game!\n");
    printf("Try to guess the original word from the scrambled version.\n\n");

    while (1) {
        // Select a random word
        int index = rand() % MAX_WORDS;
        char original[MAX_LENGTH];
        strcpy(original, words[index]);

        // Create a copy to scramble
        char scrambled[MAX_LENGTH];
        strcpy(scrambled, original);
        scrambleWord(scrambled);

        printf("The scrambled word is: %s\n", scrambled);

        int attempts = 0;
        char guess[MAX_LENGTH];

        while (attempts < MAX_ATTEMPTS) {
            printf("Enter your guess (attempt %d/%d): ", attempts + 1, MAX_ATTEMPTS);
            scanf("%s", guess);

            toLowerCase(guess);
            toLowerCase(original);

            if (strcmp(guess, original) == 0) {
                printf("Congratulations! You guessed it correctly!\n\n");
                break;
            } else {
                printf("Sorry, that's not correct. Try again!\n");
                attempts++;
            }
        }

        if (attempts == MAX_ATTEMPTS) {
            printf("You've run out of attempts. The correct word was: %s\n\n", original);
        }

        char playAgain;
        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playAgain);

        if (tolower(playAgain) != 'y') {
            printf("Thanks for playing! Goodbye!\n");
            break;
        }

        printf("\n");
    }

    return 0;
}
