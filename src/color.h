#ifndef COLOR_H
#define COLOR_H

struct color {
	float r;
	float g;
	float b;
	float a;
};

struct color hex_to_color(const char *hex);

#endif /* COLOR_H */
