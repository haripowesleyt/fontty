#pragma once

typedef unsigned int rgb_value_t;

typedef struct {
    rgb_value_t red;
    rgb_value_t green;
    rgb_value_t blue;
} rgb_t;

/*Converts a color name to RGB values*/
rgb_t *color_name_to_rgb(const char *name, rgb_t *buffer);

/*Converts an rgb string to RGB values*/
rgb_t *color_rgb_to_rgb(const char *rgb, rgb_t *buffer);

/*Converts a hex string to RGB values*/
rgb_t *color_hex_to_rgb(const char *hex, rgb_t *buffer);
