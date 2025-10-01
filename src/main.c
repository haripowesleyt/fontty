#include <ctype.h>
#include <getopt.h>
#include <stdio.h>
#include <string.h>

#include "color.h"
#include "style.h"

#define VERSION_MAJOR 1
#define VERSION_MINOR 0
#define VERSION_PATCH 0

#define HELP_INFO                                                                                  \
    "\n  fontty: change terminal font color and style\n"                                           \
    "\n  Usage: fontty [options]\n"                                                                \
    "\n  Options:\n"                                                                               \
    "      -c, --color        font color\n"                                                        \
    "      -s, --style        font style\n"                                                        \
    "      -p, --print        print value\n"                                                       \
    "      -n, --newline      add newline\n"                                                       \
    "      -q, --quiet        suppress warnings\n"                                                 \
    "      -r, --reset        reset defaults\n"                                                    \
    "      -h, --help         display help info\n"                                                 \
    "      -V, --version      output version info\n\n"

#define VERSION_INFO                                                                               \
    "fontty %d.%d.%d (C) 2025 Haripo Wesley T.\n", VERSION_MAJOR, VERSION_MINOR, VERSION_PATCH

#define STYLE_DELIMITER "+"
#define ANSI_RESET "\033[0m"

int main(int argc, char *argv[])
{
    char *color = nullptr;
    char *style = nullptr;
    char *print_value = nullptr;
    bool newline_flag = false;
    bool reset_flag = false;
    bool quiet_flag = false;

    while (true) {
        static struct option long_options[] = {
            {"color", required_argument, 0, 'c'},
            {"style", required_argument, 0, 's'},
            {"print", required_argument, 0, 'p'},
            {"newline", no_argument, 0, 'n'},
            {"quiet", no_argument, 0, 'q'},
            {"reset", no_argument, 0, 'r'},
            {"help", no_argument, 0, 'h'},
            {"version", no_argument, 0, 'V'},
        };

        int option_index;
        int option = getopt_long(argc, argv, "c:s:p:nqrhV", long_options, &option_index);

        if (option == -1)
            break;

        switch (option) {
        case 0:
            break;
        case 'c':
            color = optarg;
            break;
        case 's':
            style = optarg;
            break;
        case 'p':
            print_value = optarg;
            break;
        case 'n':
            newline_flag = true;
            break;
        case 'q':
            quiet_flag = true;
            break;
        case 'r':
            reset_flag = true;
            break;
        case 'h':
            printf(HELP_INFO);
            return 0;
        case 'V':
            printf(VERSION_INFO);
            return 0;
        case '?':
            break;
        default:
            return 1;
        }
    }

    if (color) {
        rgb_t buffer;
        rgb_t *rgb_values = nullptr;

        if (isalpha(*color))
            rgb_values = color_name_to_rgb(color, &buffer);
        else if (isdigit(*color))
            rgb_values = color_rgb_to_rgb(color, &buffer);
        else
            goto warn;

        if (!rgb_values)
            rgb_values = color_hex_to_rgb(color, &buffer);

        if (rgb_values)
            printf("\033[38;2;%d;%d;%dm", rgb_values->red, rgb_values->green, rgb_values->blue);
        else
        warn:
            if (!quiet_flag)
                printf("fontty: invalid color '%s'\n", color);
    }

    if (style) {
        style = strtok(style, STYLE_DELIMITER);
        while (style) {
            int style_code = style_to_ansi_code(style);
            if (style_code != -1)
                printf("\033[%dm", style_code);
            else if (!quiet_flag)
                printf("fontty: invalid style '%s'\n", style);
            style = strtok(nullptr, STYLE_DELIMITER);
        }
    }

    if (print_value)
        printf("%s", print_value);

    if (reset_flag)
        printf(ANSI_RESET);

    if (newline_flag)
        printf("\n");

    return 0;
}
