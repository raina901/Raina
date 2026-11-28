#include <raylib.h>
#include <string.h>
int main()
{add
    char ans[50]="",sol[50]="",letter;
    int length,i,found,wrong=0,complete=0,screen=1,ansPosition=0;#include <raylib.h>
#include <string.h>
int main()
{
    char ans[50]="",sol[50]="",letter;
    int length,i,found,wrong=0,complete=0,screen=1,ansPosition=0;
    /* COLORS */
    Color darkBrown={45,25,15,255};
    Color golden={255,200,60,255};
    InitWindow(800,600,"Hangman Game");
    SetTargetFPS(60);
    while(!WindowShouldClose())
    {
        /* PERSON 1 INPUT */
        if(screen==1)
        {
            int key=GetCharPressed();
            while(key>0)
            {
                if(key>='a'&&key<='z'&&ansPosition<49)
                {
                    ans[ansPosition]=(char)key;
                    ansPosition++;
                    ans[ansPosition]='\0';
                }
                key=GetCharPressed();
            }
            if(IsKeyPressed(KEY_BACKSPACE))
            {
                if(ansPosition>0)
                {
                    ansPosition--;
                    ans[ansPosition]='\0';
                }
            }
            if(IsKeyPressed(KEY_ENTER)&&ansPosition>0)
            {
                length=strlen(ans);
                for(i=0;i<length;i++)
                {
                    sol[i]='_';
                }
                sol[length]='\0';
                screen=2;
            }
        }
        /* PERSON 2 INPUT */
        else if(screen==2)
        {
            int key=GetCharPressed();
            while(key>0)
            {
                if(key>='a'&&key<='z')
                {
                    letter=(char)key;
                    found=0;
                    for(i=0;i<length;i++)
                    {
                        if(ans[i]==letter)
                        {
                            sol[i]=letter;
                            found=1;
                        }
                    }
                    if(found==0)
                    {
                        wrong=wrong+1;
                    }
                    complete=1;
                    for(i=0;i<length;i++)
                    {
                        if(sol[i]=='_')
                        {
                            complete=0;
                        }
                    }
                    if(complete==1)
                    {
                        screen=3;
                    }
                    else if(wrong==7)
                    {
                        screen=4;
                    }
                }
                key=GetCharPressed();
            }
        }
        /* DRAWING */
        BeginDrawing();
        ClearBackground(darkBrown);
        /* PERSON 1 SCREEN */
        if(screen==1)
        {
            DrawText("Over to Person 1",250,120,35,golden);
            DrawText("Enter one word:",200,220,25,WHITE);
            /* INPUT BOX */
            DrawRectangleLines(200,270,400,60,WHITE);
            /* PERSON 1'S WORD */
            DrawText(ans,220,285,30,golden);
            DrawText("Press ENTER when finished",220,370,20,LIGHTGRAY);
        }
        /* PERSON 2 SCREEN */
        else if(screen==2)
        {
            DrawText("Over to Person 2",270,30,30,golden);
            /* HANGMAN STAKE */
            DrawLine(100,450,350,450,WHITE);
            DrawLine(170,450,170,100,WHITE);
            DrawLine(170,100,400,100,WHITE);
            DrawLine(400,100,400,150,WHITE);
            /* WRONG 1 - HEAD */
            if(wrong>=1)
            {
                DrawCircleLines(400,180,30,WHITE);
            }
            /* WRONG 2 - SPINE */
            if(wrong>=2)
            {
                DrawLine(400,210,400,320,WHITE);
            }
            /* WRONG 3 - FIRST HAND */
            if(wrong>=3)
            {
                DrawLine(400,240,340,280,WHITE);
            }
            /* WRONG 4 - SECOND HAND */
            if(wrong>=4)
            {
                DrawLine(400,240,460,280,WHITE);
            }
            /* WRONG 5 - FIRST LEG */
            if(wrong>=5)
            {
                DrawLine(400,320,350,390,WHITE);
            }
            /* WRONG 6 - SECOND LEG */
            if(wrong>=6)
            {
                DrawLine(400,320,450,390,WHITE);
            }
            /* SOL */
            int x=500;
            for(i=0;i<length;i++)
            {
                DrawText(TextFormat("%c",sol[i]),x,250,35,golden);
                x=x+35;
            }
            DrawText("Type a letter",520,330,25,WHITE);
        }
        /* WIN SCREEN */
        else if(screen==3)
        {
            DrawText("Person 2 wins!",250,220,40,golden);
            DrawText(TextFormat("The word was: %s",ans),250,300,25,WHITE);
        }
        /* LOSE SCREEN */
        else if(screen==4)
        {
            DrawText("Person 2 loses!",240,220,40,golden);
            DrawText(TextFormat("The word was: %s",ans),250,300,25,WHITE);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
    /* COLORS */
    Color darkBrown={45,25,15,255};
    Color golden={255,200,60,255};
    InitWindow(800,600,"Hangman Game");
    SetTargetFPS(60);
    while(!WindowShouldClose())
    {
        /* PERSON 1 INPUT */
        if(screen==1)
        {
            int key=GetCharPressed();
            while(key>0)
            {
                if(key>='a'&&key<='z'&&ansPosition<49)
                {
                    ans[ansPosition]=(char)key;
                    ansPosition++;
                    ans[ansPosition]='\0';
                }
                key=GetCharPressed();
            }
            if(IsKeyPressed(KEY_BACKSPACE))
            {
                if(ansPosition>0)
                {
                    ansPosition--;
                    ans[ansPosition]='\0';
                }
            }
            if(IsKeyPressed(KEY_ENTER)&&ansPosition>0)
            {
                length=strlen(ans);
                for(i=0;i<length;i++)
                {
                    sol[i]='_';
                }
                sol[length]='\0';
                screen=2;
            }
        }
        /* PERSON 2 INPUT */
        else if(screen==2)
        {
            int key=GetCharPressed();
            while(key>0)
            {
                if(key>='a'&&key<='z')
                {
                    letter=(char)key;
                    found=0;
                    for(i=0;i<length;i++)
                    {
                        if(ans[i]==letter)
                        {
                            sol[i]=letter;
                            found=1;
                        }
                    }
                    if(found==0)
                    {
                        wrong=wrong+1;
                    }
                    complete=1;
                    for(i=0;i<length;i++)
                    {
                        if(sol[i]=='_')
                        {
                            complete=0;
                        }
                    }
                    if(complete==1)
                    {
                        screen=3;
                    }
                    else if(wrong==7)
                    {
                        screen=4;
                    }
                }
                key=GetCharPressed();
            }
        }
        /* DRAWING */
        BeginDrawing();
        ClearBackground(darkBrown);
        /* PERSON 1 SCREEN */
        if(screen==1)
        {
            DrawText("Over to Person 1",250,120,35,golden);
            DrawText("Enter one word:",200,220,25,WHITE);
            /* INPUT BOX */
            DrawRectangleLines(200,270,400,60,WHITE);
            /* PERSON 1'S WORD */
            DrawText(ans,220,285,30,golden);
            DrawText("Press ENTER when finished",220,370,20,LIGHTGRAY);
        }
        /* PERSON 2 SCREEN */
        else if(screen==2)
        {
            DrawText("Over to Person 2",270,30,30,golden);
            /* HANGMAN STAKE */
            DrawLine(100,450,350,450,WHITE);
            DrawLine(170,450,170,100,WHITE);
            DrawLine(170,100,400,100,WHITE);
            DrawLine(400,100,400,150,WHITE);
            /* WRONG 1 - HEAD */
            if(wrong>=1)
            {
                DrawCircleLines(400,180,30,WHITE);
            }
            /* WRONG 2 - SPINE */
            if(wrong>=2)
            {
                DrawLine(400,210,400,320,WHITE);
            }
            /* WRONG 3 - FIRST HAND */
            if(wrong>=3)
            {
                DrawLine(400,240,340,280,WHITE);
            }
            /* WRONG 4 - SECOND HAND */
            if(wrong>=4)
            {
                DrawLine(400,240,460,280,WHITE);
            }
            /* WRONG 5 - FIRST LEG */
            if(wrong>=5)
            {
                DrawLine(400,320,350,390,WHITE);
            }
            /* WRONG 6 - SECOND LEG */
            if(wrong>=6)
            {
                DrawLine(400,320,450,390,WHITE);
            }
            /* SOL */
            int x=500;
            for(i=0;i<length;i++)
            {
                DrawText(TextFormat("%c",sol[i]),x,250,35,golden);
                x=x+35;
            }
            DrawText("Type a letter",520,330,25,WHITE);
        }
        /* WIN SCREEN */
        else if(screen==3)
        {
            DrawText("Person 2 wins!",250,220,40,golden);
            DrawText(TextFormat("The word was: %s",ans),250,300,25,WHITE);
        }
        /* LOSE SCREEN */
        else if(screen==4)
        {
            DrawText("Person 2 loses!",240,220,40,golden);
            DrawText(TextFormat("The word was: %s",ans),250,300,25,WHITE);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}