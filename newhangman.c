#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
// create a new hangman game
// add the hint part
//  draw the hanged man

// struct for storing words + hints
typedef struct
{
    char *word;
    char *hint
} secretword;
void drawhangman(int errorcount)
{
    const char *hangmanstages[] = {
        "_______",
        "|     o",
        "|    /|\\",
        "|    / \\"};
    for (int i = 0; i <= errorcount; i++)
    {
        printf("%s\n", hangmanstages[i]);
    }
}
void guesscheck(char c, char *word, char *guessedword, int *errorcount, bool *characterguessed)
{
    // check if the letter is already guessed
    if (characterguessed[c - 'a'] == true)
    {
        printf("character already guessed\n");
        return;
    }
    // check if the character exist
    // if exist change the guessed word and changed characterguessed of that character to true
    // else increase the errorcount by 1
    bool goodguess = false;
    for (int i = 0; i < strlen(word); i++)
    {
        if (c == word[i])
        {
            guessedword[i] = word[i];
            characterguessed[c - 'a'] = true;
            goodguess = true;
        }
    }
    if (goodguess)
    {
        printf("good guess \n");
    }
    else
    {
        printf("wrong guess\n");
        (*errorcount)++;
    }
}
int main()
{
    const secretword secretwords[] = {
        {"computer", "a digital box"},
        {"couch", "a piece of fourniture to sit on"},
        {"mosque", "muslims' place of worship"},
        {"couscous", "tunisian meal"}};

    // generate the random word
    srand(time(NULL));
    const secretword secret_word = secretwords[rand() % 4];
    bool charactersguessed[26] = {false};
    // intialize the guessed word
    char *guessedword = malloc(strlen(secret_word.word) + 1);
    for (int i = 0; i < strlen(secret_word.word); i++)
        guessedword[i] = '-';
    guessedword[strlen(secret_word.word)] = '\0';
    // tell the user to guess it character by character
    // if the user is right we give him the character placement
    // if the user is wrong we start drawing the hangman
    printf("hint: %s\n", secret_word.hint);
    int errorcount = 0;
    char c;
    do
    {
        printf("enter the character: ");
        scanf(" %c", &c);
        // print the guessed word
        // if the character appear more than once, should print all its apperances
        // if the character already guessed you should print you already have guessed it
        guesscheck(c, secret_word.word, guessedword, &errorcount, charactersguessed);
        // if the user is wrong we print the hangman and we add 1 to the errorcount
        printf("word: %s\n", guessedword);
        drawhangman(errorcount);
        if (strcmp(guessedword, secret_word.word) == 0)
        {
            printf("you won !\n");
            break;
        }
    } while (errorcount < 3);
    if (errorcount == 3)
    {
        printf("you lost \n");
        printf("the word was %s\n", secret_word.word);
    }
    return 0;
}
