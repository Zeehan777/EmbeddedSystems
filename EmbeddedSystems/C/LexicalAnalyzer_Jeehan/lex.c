#include <stdio.h>
#include <ctype.h>
#include <string.h>

void keyw(char *p);

int i = 0;

char keys[32][10] = {
    "auto", "break", "case", "char", "const", "continue", "default",
    "do", "double", "else", "enum", "extern", "float", "for", "goto",
    "if", "int", "long", "register", "return", "short", "signed",
    "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while"
};

int main(int argc, char **argv)
{
    char ch;
    char next;
    char str[25];
    char seps[15] = " \t\n,;(){}[]#\"<>";
    int j;
    FILE *f1;

    if (argc == 1)
    {
        printf("Error: \tInvalid Argument\n");
        printf("Usage: \t./lexer <.c file>\n");
        return 0;
    }

    f1 = fopen(argv[1], "r");

    if (f1 == NULL)
    {
        printf("file not found\n");
        return 0;
    }

    printf("Open\t: %s : Success\n", argv[1]);
    printf("Parsing\t: %s : Started\n\n", argv[1]);

    while ((ch = fgetc(f1)) != EOF)
    {
        if (ch == '/')
        {
            next = fgetc(f1);

            if (next == '/')
            {
                while ((ch = fgetc(f1)) != '\n' && ch != EOF)
                {
                }

                i = 0;
                continue;
            }

            if (next == '*')
            {
                while ((ch = fgetc(f1)) != EOF)
                {
                    if (ch == '*')
                    {
                        next = fgetc(f1);

                        if (next == '/')
                        {
                            break;
                        }

                        ungetc(next, f1);
                    }
                }

                i = 0;
                continue;
            }

            ungetc(next, f1);
        }

        if (ch == '"')
        {
            printf("Literal \t: \"");

            while ((ch = fgetc(f1)) != EOF)
            {
                printf("%c", ch);

                if (ch == '"')
                {
                    break;
                }
            }

            printf("\n");
            i = 0;
            continue;
        }

        if (ch == '\'')
        {
            printf("Literal \t: '");

            while ((ch = fgetc(f1)) != EOF)
            {
                printf("%c", ch);

                if (ch == '\'')
                {
                    break;
                }
            }

            printf("\n");
            i = 0;
            continue;
        }

        if (ch == '+' || ch == '-' || ch == '=' || ch == '!' ||
            ch == '<' || ch == '>' || ch == '&' || ch == '|' ||
            ch == '*' || ch == '/' || ch == '%')
        {
            str[i] = '\0';
            keyw(str);

            next = fgetc(f1);

            if ((ch == '+' && next == '+') ||
                (ch == '-' && next == '-') ||
                (ch == '=' && next == '=') ||
                (ch == '!' && next == '=') ||
                (ch == '<' && next == '=') ||
                (ch == '>' && next == '=') ||
                (ch == '&' && next == '&') ||
                (ch == '|' && next == '|') ||
                (ch == '+' && next == '=') ||
                (ch == '-' && next == '=') ||
                (ch == '*' && next == '=') ||
                (ch == '/' && next == '=') ||
                (ch == '%' && next == '='))
            {
                printf("Operator\t: %c%c\n", ch, next);
            }
            else
            {
                printf("Operator\t: %c\n", ch);
                ungetc(next, f1);
            }

            i = -1;
        }

        for (j = 0; j <= 14; j++)
        {
            if (i == -1)
            {
                break;
            }

            if (ch == seps[j])
            {
                if (ch == '#')
                {
                    printf("Header File\t: ");

                    while (ch != '>')
                    {
                        printf("%c", ch);
                        ch = fgetc(f1);
                    }

                    printf("%c\n", ch);
                    i = -1;
                    break;
                }

                str[i] = '\0';
                keyw(str);
            }
        }

        if (i != -1)
        {
            str[i] = ch;
            i++;
        }
        else
        {
            i = 0;
        }
    }

    printf("\nParsing\t: %s : Done\n\n", argv[1]);

    fclose(f1);

    return 0;
}

void keyw(char *p)
{
    int k;
    int flag = 0;

    for (k = 0; k <= 31; k++)
    {
        if (strcmp(keys[k], p) == 0)
        {
            printf("Keyword         : %s\n", p);
            flag = 1;
            break;
        }
    }

    if (flag == 0)
    {
        if (isdigit(p[0]))
        {
            printf("Literal \t: %s\n", p);
        }
        else
        {
            if (p[0] != '\0')
            {
                printf("Identifier\t: %s\n", p);
            }
        }
    }

    i = -1;
}