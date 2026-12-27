#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined (__unix__)
    bool is_window_in_foreground(char *target_application) {
        char *env = getenv("XDG_SESSION_TYPE");
        char *desktop_env = getenv("XDG_CURRENT_DESKTOP");
        char *bash_command = NULL;
        if (env != NULL && (env[0] == 'x' || env[0] == 'X')) { //for x11
            bash_command = "xdotool getwindowfocus getwindowname";
        }
        if (env != NULL && (env[0] == 'w' || env[0] == 'W')) { //for wayland
            if (desktop_env[0] == 'K' || desktop_env[0] == 'k') { //for kde
                bash_command = "kdotool getactivewindow getwindowname 2>/dev/null";
            }
            else if (desktop_env[0] == 'g' || desktop_env[0] == 'G') { //for gnomme
                bash_command = "gdbus call --session --dest org.gnome.Shell "
                    "--object-path /org/gnome/Shell/Extensions/Windows "
                    "--method org.gnome.Shell.Extensions.Windows.List";
            }
        }
        if (bash_command != NULL) {
            FILE *fp;
            char buffer[1024];
            fp = popen(bash_command, "r");
            if (fgets(buffer, sizeof(buffer), fp) != NULL) {
                if (strcasestr(buffer, target_application) != NULL) {
                    pclose(fp);
                    return true;
                }
            }
            pclose(fp);
        }
        return false;       
    }
    bool is_window_open (char *target_application) {
    char command [128];
    snprintf(command, sizeof(command), "pgrep %s", target_application);

    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("popopen failed");
        return false;
    }

    char buffer[32];
    bool is_running = false;

    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        is_running = true;
    }
    pclose(fp);
    return is_running;
} 
#elif defined(_WIN32) || defined(_WIN64)
    #include <Windows.h>
    bool is_window_in_foreground (char *target_application) {
        char foreground_window [512];
        GetWindowText(GetForegroundWindow(), foreground_window, 512);
        if (strcasestr(buffer, target_application) != NULL) {
            return true;
        }
        return false;
    }

// Using enumWindowCallback instead of FindWindow because FindWindow dumps all of
// the window header. eg: if a new notepad window is opened instead of returning "Notepad",
// it will return something like : "Notepad:- Untitled Window". 

// Bool CALLBACK is a type defined in Windows. EnumWIndows ia a Windows API
// EnumWindow loops thr all the currently opened window. If there are still windows left 
// to be looped it will return true, else false.
//  enumWindowCallback is the user defined code which is used to process the Window found.
    bool is_window_open (char *target_application) {
        bool window_open = false;
        BOOL CALLBACK enumWindowCallback (HWND hwnd, LPARAM lParam) {
            int length = GetWindowTextLength(hwnd);
            char* buffer = malloc(length + 1);
            GetWindowText(hwnd, buffer, length + 1);
            //replace strstrIA with custom checking.
            if (StrStrIA(buffer, target_application) != NULL) {
                if (IsWindowVisible(hwnd) ){
                    free(buffer);
                    window_open = true;
                    return FALSE;
                }
            }
            return TRUE;
        }
        LPARAM lParam2;
        EnumWindows(enumWindowCallback, lParam2);
        return window_open;
    }
#endif

