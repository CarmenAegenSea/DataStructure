#include <math.h>
#include <stdio.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double z;
} Vec3;

typedef struct {
    double base;
    double height;
    double radius;
} Tier;

static const Tier tiers[] = {
    { 0.52, 1.68, 1.18 },
    { 1.32, 1.55, 0.91 },
    { 2.12, 1.31, 0.65 }
};

static Vec3 rotate(Vec3 p, double angle, double tilt) {
    double ca = cos(angle), sa = sin(angle);
    double ct = cos(tilt), st = sin(tilt);
    double x = p.x * ca + p.z * sa;
    double z = -p.x * sa + p.z * ca;

    return (Vec3) {
        x,
        p.y * ct - z * st,
        p.y * st + z * ct
    };
}

static void plot(Vec3 point, Vec3 normal, char glyph, double angle,
                 double tilt, double z_buffer[WIDTH * HEIGHT],
                 char image[WIDTH * HEIGHT],
                 unsigned char colors[WIDTH * HEIGHT],
                 unsigned char color) {
    const char *shades = " .:-=+*#%@";
    Vec3 p = rotate(point, angle, tilt);
    Vec3 n = rotate(normal, angle, tilt);
    int x = WIDTH / 2 + (int)(16.0 * p.x);
    int y = HEIGHT - 2 - (int)(5.5 * p.y);

    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }

    int index = x + WIDTH * y;
    if (p.z <= z_buffer[index]) {
        return;
    }
    z_buffer[index] = p.z;

    if (glyph != '\0') {
        image[index] = glyph;
        colors[index] = color;
        return;
    }

    double light = 0.25 * n.x + 0.78 * n.y + 0.57 * n.z;
    if (light < 0.0) {
        light = 0.0;
    }
    int shade = (int)((0.16 + 0.84 * light) * 9.0);
    if (shade > 9) {
        shade = 9;
    }
    image[index] = shades[shade];
}

static void plot_bauble(Vec3 point, double angle, double tilt,
                        double z_buffer[WIDTH * HEIGHT],
                        char image[WIDTH * HEIGHT],
                        unsigned char colors[WIDTH * HEIGHT],
                        unsigned char color) {
    Vec3 p = rotate(point, angle, tilt);
    int center_x = WIDTH / 2 + (int)(16.0 * p.x);
    int center_y = HEIGHT - 2 - (int)(5.5 * p.y);
    int left = center_x - 1;
    int top = center_y - 1;

    for (int dy = 0; dy < 2; ++dy) {
        for (int dx = 0; dx < 2; ++dx) {
            int x = left + dx;
            int y = top + dy;
            if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
                continue;
            }

            int index = x + WIDTH * y;
            if (p.z > z_buffer[index]) {
                z_buffer[index] = p.z;
                image[index] = 'o';
                colors[index] = color;
            }
        }
    }
}

static double tier_radius(const Tier *tier, double v) {
    return tier->radius * pow(1.0 - v, 0.78);
}

static void render_tier(const Tier *tier, int tier_index, double angle,
                        double tilt, double z_buffer[WIDTH * HEIGHT],
                        char image[WIDTH * HEIGHT],
                        unsigned char colors[WIDTH * HEIGHT]) {
    const int vertical_steps = 48;
    const int around_steps = 160;

    for (int i = 0; i <= vertical_steps; ++i) {
        double v = (double)i / vertical_steps;
        double y = tier->base + tier->height * v;
        for (int j = 0; j < around_steps; ++j) {
            double theta = 2.0 * PI * j / around_steps;
            double branch_wave = 1.0 + 0.045 * cos(10.0 * theta + tier_index);
            double radius = tier_radius(tier, v) * branch_wave;
            Vec3 point = {
                radius * cos(theta),
                y,
                radius * sin(theta)
            };
            Vec3 normal = {
                cos(theta),
                tier->radius / tier->height,
                sin(theta)
            };
            plot(point, normal, '\0', angle, tilt, z_buffer, image, colors, 0);
        }
    }
}

static void render_trunk(double angle, double tilt,
                         double z_buffer[WIDTH * HEIGHT],
                         char image[WIDTH * HEIGHT],
                         unsigned char colors[WIDTH * HEIGHT]) {
    const int height_steps = 20;
    const int around_steps = 64;

    for (int i = 0; i <= height_steps; ++i) {
        double y = 0.72 * i / height_steps;
        for (int j = 0; j < around_steps; ++j) {
            double theta = 2.0 * PI * j / around_steps;
            Vec3 point = {
                0.16 * cos(theta),
                y,
                0.16 * sin(theta)
            };
            Vec3 normal = { cos(theta), 0.0, sin(theta) };
            plot(point, normal, '|', angle, tilt, z_buffer, image, colors, 0);
        }
    }
}

static void render_decorations(double angle, double tilt,
                              double z_buffer[WIDTH * HEIGHT],
                              char image[WIDTH * HEIGHT],
                              unsigned char colors[WIDTH * HEIGHT]) {
    const double baubles[][3] = {
        { 0, 0.24, 0.25 }, { 0, 0.48, 1.80 }, { 0, 0.70, 3.25 },
        { 0, 0.38, 4.65 }, { 1, 0.30, 0.90 }, { 1, 0.58, 2.60 },
        { 1, 0.76, 4.30 }, { 2, 0.34, 0.15 }, { 2, 0.60, 2.30 },
        { 2, 0.78, 4.50 }
    };
    const unsigned char bauble_colors[] = {
        91, 96, 93, 95, 94, 92, 31, 96, 93, 95
    };

    for (size_t i = 0; i < sizeof(baubles) / sizeof(baubles[0]); ++i) {
        int tier_index = (int)baubles[i][0];
        const Tier *tier = &tiers[tier_index];
        double v = baubles[i][1];
        double theta = baubles[i][2];
        double radius = tier_radius(tier, v) * 1.20;
        Vec3 point = {
            radius * cos(theta),
            tier->base + tier->height * v,
            radius * sin(theta)
        };
        plot_bauble(point, angle, tilt, z_buffer, image, colors,
                    bauble_colors[i]);
    }

    const unsigned char light_colors[] = { 91, 93, 96, 95, 92, 94 };
    for (int i = 0; i < 24; ++i) {
        int tier_index = i / 8;
        const Tier *tier = &tiers[tier_index];
        double v = 0.12 + 0.095 * (i % 8);
        double theta = 3.2 * v * 2.0 * PI + 0.7 * tier_index;
        double radius = tier_radius(tier, v) * 1.08;
        Vec3 point = {
            radius * cos(theta),
            tier->base + tier->height * v,
            radius * sin(theta)
        };
        Vec3 normal = { cos(theta), 0.4, sin(theta) };
        plot(point, normal, '+', angle, tilt, z_buffer, image, colors,
             light_colors[i % (sizeof(light_colors) / sizeof(light_colors[0]))]);
    }
}

int main(void) {
    double z_buffer[WIDTH * HEIGHT];
    char image[WIDTH * HEIGHT];
    unsigned char colors[WIDTH * HEIGHT];
    double angle = 0.0;
    const double tilt = 0.16;

    printf("\x1b[2J");
    for (;;) {
        memset(image, ' ', sizeof(image));
        memset(colors, 0, sizeof(colors));
        for (int i = 0; i < WIDTH * HEIGHT; ++i) {
            z_buffer[i] = -1e9;
        }

        for (size_t i = 0; i < sizeof(tiers) / sizeof(tiers[0]); ++i) {
            render_tier(&tiers[i], (int)i, angle, tilt, z_buffer, image, colors);
        }
        render_trunk(angle, tilt, z_buffer, image, colors);
        render_decorations(angle, tilt, z_buffer, image, colors);

        image[1 * WIDTH + WIDTH / 2] = '*';
        image[2 * WIDTH + WIDTH / 2 - 1] = '*';
        image[2 * WIDTH + WIDTH / 2] = '*';
        image[2 * WIDTH + WIDTH / 2 + 1] = '*';
        image[3 * WIDTH + WIDTH / 2] = '|';
        colors[1 * WIDTH + WIDTH / 2] = 93;
        colors[2 * WIDTH + WIDTH / 2 - 1] = 93;
        colors[2 * WIDTH + WIDTH / 2] = 93;
        colors[2 * WIDTH + WIDTH / 2 + 1] = 93;
        colors[3 * WIDTH + WIDTH / 2] = 93;

        printf("\x1b[H");
        unsigned char active_color = 0;
        for (int i = 0; i < WIDTH * HEIGHT; ++i) {
            if (colors[i] != active_color) {
                if (colors[i] == 0) {
                    printf("\x1b[0m");
                } else {
                    printf("\x1b[%um", colors[i]);
                }
                active_color = colors[i];
            }
            putchar(image[i]);
            if (i % WIDTH == WIDTH - 1) {
                if (active_color != 0) {
                    printf("\x1b[0m");
                    active_color = 0;
                }
                putchar('\n');
            }
        }
        fflush(stdout);
        angle += 0.001;
    }
}
