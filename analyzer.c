#include "analyzer.h"
#include "maine.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>


int analize_code(char *argv[])
{
    char *keywords[] = {
        "int", "float", "char", "double", "if", "else", "while", "return", "for", "fgetc", "fgets"
         "void", "long", "short", "do", "switch", "case", "printf", "scanf", "break",
        NULL
    };

    char delimiters[] = { '(', ')', '{', '}', ';', ',', '[', ']', '.', '\0'};
    char operators[]  = { '+', '-', '*', '/', '=', '<', '>', '!', '&', '|', '%', '\0' };

    FILE *fp = fopen(argv[1], "r");
    if (!fp)
    {
        perror("Error opening file");
        return FAILURE;
    }

    char ch, token[100], buff[20];
    int flag1 = 0,Dot = 0;
    int i,j;
    char *prevs;
    char chprev;
    char delim[10];
    int top = -1;

    while ((ch = fgetc(fp)) != EOF)
    {
        /* --- Skip comments --- */
        if (ch == '/')
        {
            int next = fgetc(fp);
            if (next == '/')
            {
                while ((ch = fgetc(fp)) != '\n' && ch != EOF);
                continue;
            }
            else if (next == '*')
            {
                int prev = 0;
                while ((ch = fgetc(fp)) != EOF)
                {
                    if (prev == '*' && ch == '/')
                        break;
                    prev = ch;
                }
                continue;
            }
            else
            {
                ungetc(next, fp);
            }
        }

        /* --- Skip preprocessor lines --- */
        if (ch == '#')
        {
            while ((ch = fgetc(fp)) != '\n' && ch != EOF);
            continue;
        }

        /* --- Skip spaces --- */
        if (isspace(ch))
            continue;

        /* --- Delimiters --- */
        for (int j = 0; delimiters[j] != '\0'; j++)
        {
            if (ch == delimiters[j])
            {
                
                if(ch == '(' || ch == '[')
                {
                    top++;
                    delim[top] = ch;
                    printf("DELIMITER => %c\n", ch);
                    goto next_char;
                }
                if(((ch == ')' && delim[top] == '(') || (ch == ']' && delim[top] == '[')) && top != -1)
                {
                    top--;
                }
                else if(ch == ')'  || ch == ']') 
                {
                    if(delim[top] == '"')
                    {
                        goto dcolan;
                    }

                }
                else
                {
                   //char ex;
                   if((ch == ';' && delim[top] == '('))
                   {
                    top--;
                    printf("error: expected ‘)’ before ‘;’ token\n");
                   }
                   else if((ch == ';' && delim[top] == '[') )
                   {
                    top--;
                    printf("error: expected ‘)’ before ‘;’ token\n");
                   }
                //    else if((ch == ';' && delim[top] == '{') )
                //    {
                //     printf("error: expected ‘)’ before ‘;’ token\n");
                //    }
                }
                printf("DELIMITER => %c\n", ch);
                goto next_char;
            }
        }

        /* --- Operators --- */
        for (int j = 0; operators[j] != '\0'; j++)
        {
            if (ch == operators[j])
            {
                int load = fgetc(fp);
                if(load == ch)
                {
                    printf("OPERATOR => %c%c\n", ch,ch);
                    goto next_char;
                }
                printf("OPERATOR => %c\n", ch);
                goto next_char;
            }
        }

        /* --- Constants (numbers) --- */
        if (isdigit(ch))
        {
            i = 0,j=0;
            token[i++] = ch;
            while (isdigit(ch = fgetc(fp)) || ch == '.')
            {
                token[i++] = ch;
                if(ch == '.')
                {
                    Dot = 1;
                }
            }
            if(Dot == 1)
            {
                if(ch == 'f' || ch == 'F')
                {
                    char chr = fgetc(fp);
                    if(!isdigit(chr) || !isalpha(chr))
                    token[i++] = ch;
                    ch = chr;
                    Dot = 0;
                }
                else if(isalpha(ch) && (ch != 'f' || ch != 'F'))
                {
                    printf("error :invalid suffix %c on floating constant\n",ch);
                    Dot = 0;
                    continue;
                }
                
                
            }
            token[i] = '\0';
                   
            if(isalpha(ch) && ch != '.')
            {
                token[i++] = ch;
                buff[j++] = ch;
                while (isalpha(ch = fgetc(fp)) || ch == '_')
                    buff[j++] = ch;
                buff[j] = '\0';
                printf("error : invalid suffix %s on integer constant\n",buff);
            }
                      
            else
            {
                char *p;
                ungetc(ch, fp);
                char possible_delims[] = ".fF";
                if((p = (strpbrk(token,possible_delims))) != NULL)
                {
                    printf("FLOAT CONSTANT => %s\n", token);
                }
                else
                {
                    printf("CONSTANT => %s\n", token);
                }               
            } 
            
            continue;
        }

         /* --- String Literal --- */
        if (ch == '"')
        {
            top++;
            delim[top] = ch;
            //goto next_char;
           
            i = 0;
            token[i++] = ch;
            while (((ch = fgetc(fp)) != '"') && (ch != '\n') && (ch != ';'))
                token[i++] = ch;
            //token[i++] = '"';
            token[i] = '\0';
            if(ch == '"')
            {
                top--;
                token[i++] = '"';
                token[i] = '\0';
                printf("STRING LITERAL => %s\n", token);
                goto next_char;
            }
            dcolan :
            if((ch == '"' && delim[top] == '"'))
            {
                top--;
                printf("STRING LITERAL => %s\n", token);            
            }
            else if(ch == ')' || ch == '}' || ch == ']') 
            {
                printf("error: missing terminating %c character\n",delim[top]); 
                top--;           
            }
            if(top != -1)
            continue;
            else
            goto next_char;
        }
       


        /* --- Identifiers / Keywords --- */
        if (isalpha(ch) || ch == '_')
        {
            i = 0;
            token[i++] = ch;
            while (isalnum(ch = fgetc(fp)) || ch == '_')
                token[i++] = ch;
            token[i] = '\0';
            ungetc(ch, fp);

            int isKeyword = 0;
            for (int k = 0; keywords[k] != NULL; k++)
            {
                if (strcmp(token, keywords[k]) == 0)
                {
                    printf("KEYWORD => %s\n", token);
                    for(int l=0;l<3;l++)
                    {
                        if(strcmp(token,keywords[l]))
                        {
                            prevs = keywords[l];
                            break;
                        }
                    }
                    isKeyword = 1;
                    break;
                }
            }

            if (!isKeyword)
            {
                printf("IDENTIFIER => %s\n", token);
            }
                

            

            continue;
        }

        next_char:
        continue;
    }

    fclose(fp);
    return SUCCESS;
}
