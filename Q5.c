#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

int mainMenu()
{
    system("cls");    
    printf("\nMessage Encoder/Decoder\n\n");
    
    printf("[Main Menu]\n  [1] Encode Message\n  [2] Decode Message\n  [3] Exit");
   
    char userInput[63];        
    while (true)
    {
        printf("\nEnter an option [1-3]: ");
        fgets(userInput, sizeof(userInput), stdin);
        if   ((strlen(userInput) == 2) && (userInput[0] == '1' || userInput[0] == '2' || userInput[0] == '3'))
        {
            switch(userInput[0])
            {
                case '1': return 1;
                case '2': return 2;
                case '3': return 3;
            }
        }
        else { printf("> [!] Enter either 1, 2, or 3"); }
    }
}
void getUserMessage(char type, char userMessage[], int messageSize)
{
    
    printf("\n\n[%s Message]", (type == 'e')? "Encode" : "Decode");
    while (true)
    {
        printf("\nEnter the message to %s: ", (type == 'e')? "encode" : "decode");
        fgets(userMessage, messageSize, stdin);
        if (strlen(userMessage) == 1)           
        {
            printf("> [!] Please enter something");
            continue;
        }
        else
        {
            userMessage[strlen(userMessage) - 1] = '\0';       
            break;
        }
    }
}
void encodeMessage(char message[])
{
	int i;
    int len = strlen(message);
    char reversedMessage[len + 1];

    for (i = 0; i < len; i++)
    { 
        reversedMessage[i] = message[len - 1 - i];
    }
    reversedMessage[len] = '\0';    

    char encodedMessage[len + 1];
    for (i = 0; i < len; i++)
    {
        encodedMessage[i] = (char) (reversedMessage[i] ^ 18);     
    }
    encodedMessage[len] = '\0';


    printf("  > Original: [%s]\n  > Reversed: [%s]\n  > Encoded:  [%s]", message, reversedMessage, encodedMessage);
}
void decodeMessage(char message[])
{
	int i;
    int len = strlen(message);
    char decodedMessage[len + 1];
    for (i = 0; i < len; i++)
    {
        decodedMessage[i] = (char) (message[i] ^ 18);
    }
    decodedMessage[len] = '\0';

    char reversedMessage[len + 1];

    for (i = 0; i < len; i++)
    { 
        reversedMessage[i] = decodedMessage[len - 1 - i]; 
    }
    reversedMessage[len] = '\0';      
    

    printf("  > Original: [%s]\n  > Decoded: [%s]\n  > Reversed: [%s]", message, decodedMessage, reversedMessage);
}
void pressEnterToContinue(char buffer[])
{
    char userInput[63];     
    printf("\n\n\nPress Enter to Continue: ");
    fgets(userInput, sizeof(userInput), stdin);
}

int main()
{
    char userInput[63];

    while (true)
    {
        switch(mainMenu())
        {
            case 1:
                getUserMessage('e', userInput, sizeof(userInput));       
                encodeMessage(userInput);                                
                break;
            case 2:
                getUserMessage('d', userInput, sizeof(userInput));       
                decodeMessage(userInput);                                  
                break;
            case 3: return 0;                                             
        }

        pressEnterToContinue(userInput);         
    }
}
