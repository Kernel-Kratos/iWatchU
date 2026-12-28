#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "machine_state.h"
#include "raylib.h"
#include "stopwatch.h"
#include "window_state.h"

int commands(int argc, char *argv[]);

char *target_application; //for application open.
char *target_process; //for window open. 

int main (int argc, char *argv[1]) {
    int command_return = commands(argc, argv);
    if (command_return == 1) {
        return 1;
    }
    stopwatch_context *now = malloc(sizeof(stopwatch_context)); 
    now -> accumulated_time.tv_nsec = 0;
    now -> accumulated_time.tv_sec = 0;
    stopwatch *stopwatch_frontend = malloc(sizeof(stopwatch));
    stopwatch_frontend -> milliseconds = 0;
    stopwatch_frontend -> seconds = 0;
    stopwatch_frontend -> minutes = 0;
    stopwatch_frontend -> hours = 0;
    char time_text[64];
    SetConfigFlags (FLAG_WINDOW_TRANSPARENT);
    SetConfigFlags (FLAG_WINDOW_UNDECORATED);
    SetConfigFlags (FLAG_WINDOW_TOPMOST);
    int screen_width = 120;
    int screen_height = 75;
    InitWindow(screen_width, screen_height, "iWatchU");
    Vector2 dragOffset = {0.0f, 0.0f};
    bool isDragging = false;
    bool is_window_tracking = false;
    
    //Unit to be added/subtracted from window/text dimensions
   int scale = 0;
   int x = 0;
   int y = 0;
   int font_size = 0;

    SetTargetFPS(30);
    while (is_window_open(target_application) && !WindowShouldClose()) {
        if (!is_window_tracking &&  is_window_in_foreground(argv[1])) {
            start_time_for_stopwatch(now);
            is_window_tracking = true;
        }
        Vector2 mousePos = GetMousePosition();
        Vector2 windowPos = GetWindowPosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            isDragging = true;
            dragOffset = mousePos;
        }
        if (isDragging) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                int newWinX = (int) (windowPos.x + mousePos.x - dragOffset.x);
                int newWinY = (int) (windowPos.y + mousePos.y - dragOffset.y);
                SetWindowPosition (newWinX, newWinY);
            }
            else {
                isDragging = false;
            }
        }
        int keyPressed = GetKeyPressed();
        if ((keyPressed == 329 || keyPressed == 57 )&& scale <= 11) {
            scale += 1;
            x += 16; 
            y += 10;
            SetWindowSize(screen_width+x, screen_height+y);
            font_size += 2;
        }
        else if ((keyPressed == 320||keyPressed == 48) && scale >= -1) {
            scale -= 1;
            x = scale * 16; 
            y += scale *10;
            SetWindowSize(screen_width+x, screen_height+y);
            font_size = scale * 2;
        }
        if (is_window_in_foreground(target_application)) {
            stopwatch_function(now, stopwatch_frontend);
        }
        else {
            if (is_window_tracking){
                pause_stopwatch(now);
                is_window_tracking = false;
            }
        }
        snprintf(time_text, sizeof(time_text), "%02d:%02d:%02d", stopwatch_frontend -> hours, stopwatch_frontend -> minutes, stopwatch_frontend -> seconds);
        BeginDrawing();
            ClearBackground(BLANK);
            int text_width =  MeasureText(time_text, 20 + font_size);
            int application_name_width = MeasureText(target_application, 20 + font_size);
            int x1 = (GetScreenWidth() - text_width) / 2;
            int y1 = (GetScreenHeight() - (20 + font_size + 5)) / 2;
            DrawText(time_text, x1, y1, 20+font_size, RED);
            DrawText(target_application, (GetScreenWidth() - application_name_width) / 2 , y1 - (20 + font_size), 20+font_size, WHITE);
        EndDrawing();
    }
    free (now);
    free (stopwatch_frontend);    
    return 0;
}

int commands (int argc, char *argv[]) {
    switch (argc) {
        case 1: 
            printf("Please provide name of the application/software you want to track.\n Or use iWatchu -h to get help.\n");
            return 1;
            break;
        case 2:
            if (strcmp(argv[1], "-h") == 0){ //i might need to use strcmp. :( 
                printf("todo.\n");
                return 1;
            }
            else {
                printf("Now we start tracking %s \n", argv[1]);
                target_process = argv[1];
                target_application = argv[1];
            }
            break;
        case 3:
            target_process = argv[1];
            target_application = argv[2];
            break;
    }
    return 0;
}


// -h for help. write libreoffice writer as an example. (i have no clue how this is gonna work on windows).i'll wrap it #ifdef...
// -s to search using grep.  
// add checks for error/bad/invalid user input.