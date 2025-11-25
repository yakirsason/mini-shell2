#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "executor.h"

#define MAX_INPUT 1024

int main()
{
    char input[MAX_INPUT];//מגידרים מערך תווים שיכיל את הפקודה שהמשתמש כותב
    while(1)//לולאה שרצה עד שהמשתמש מתחיל לצאת חשוב לשלים שתמיד ירו.
    {
        printf("mini-shell> ");//הדפסת הפרומט
        fflush(stdout);//הדפסה מיידית מרוקן את הפאבר שלו וגורם להדפסה של הפרינטאפ להיות באותו רגע בלי תקיעות

        if(!fgets(input,MAX_INPUT,stdin))//מטרת הלולאה היא לקורא שורות מהקלט ומכניסה לתוך הINPUT שומרת את כל הרווחים ומוסיפה ירידת שורה
                            //מחזירה NULL אם נגמר הקלט
        {
            break;//אם אין יותר קלט אז שיצא מהשל
        }
        input[strcspn(input,"\n")]='\0';//מחפשץ את התו הראשון של ירידת שורה ומחזירה את האינטקסם שלו ובתוכה אנחנו שמים נאלל כדי להסיר את הירידת שורה 
                                        //כיוון שהירידת שורה מפריע לexecvp כי היא לא משתמשת בתו הזה 
        if(strcmp(input,"exit")==0)
        break;
        
        char **args=parse_input(input);//

        execute_command(args);

        free_args(args);
    }
    return 0;
}