#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* shape types */
#define DOT 0
#define LINE 1
#define TRIANGLE 2
#define SQUARE 3
#define RECTANGLE 4

/* property types */
#define AREA 0
#define PERIMETER 1
#define DISTANCE 2

/* every struct has int type as its FIRST member */
typedef struct
{
    int type;
    float x, y;
} Dot;

typedef struct
{
    int type;
    float x1, y1, x2, y2;
} Line;

typedef struct
{
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;

typedef struct
{
    int type;
    float x, y, side; /* x,y is the bottom-left corner */
} Square;

typedef struct
{
    int type;
    float x, y, width, height; /* x,y is the bottom-left corner */
} Rectangle;

/* distance between two points */
float findDistance(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

/* returns area, perimeter/length or distance from origin.
   Distance is measured from (0,0) to the center of the shape */
float calculateProperty(void *shapePtr, int propertyType)
{
    /* first member of every shape is the type */
    int type = *(int *)shapePtr;

    switch (type)
    {
    case DOT:
    {
        Dot *d = (Dot *)shapePtr;

        if (propertyType == DISTANCE)
            return findDistance(0, 0, d->x, d->y);

        return 0; /* a dot has no area or length */
    }

    case LINE:
    {
        Line *l = (Line *)shapePtr;

        if (propertyType == PERIMETER)
            return findDistance(l->x1, l->y1, l->x2, l->y2);

        if (propertyType == DISTANCE)
            return findDistance(0, 0, (l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2);

        return 0; /* a line has no area */
    }

    case TRIANGLE:
    {
        Triangle *t = (Triangle *)shapePtr;

        if (propertyType == AREA)
        {
            float value = t->x1 * (t->y2 - t->y3) +
                          t->x2 * (t->y3 - t->y1) +
                          t->x3 * (t->y1 - t->y2);
            return fabs(value) / 2;
        }

        if (propertyType == PERIMETER)
        {
            float side1 = findDistance(t->x1, t->y1, t->x2, t->y2);
            float side2 = findDistance(t->x2, t->y2, t->x3, t->y3);
            float side3 = findDistance(t->x3, t->y3, t->x1, t->y1);
            return side1 + side2 + side3;
        }

        if (propertyType == DISTANCE)
        {
            float centerX = (t->x1 + t->x2 + t->x3) / 3;
            float centerY = (t->y1 + t->y2 + t->y3) / 3;
            return findDistance(0, 0, centerX, centerY);
        }

        return 0;
    }

    case SQUARE:
    {
        Square *s = (Square *)shapePtr;

        if (propertyType == AREA)
            return s->side * s->side;

        if (propertyType == PERIMETER)
            return 4 * s->side;

        if (propertyType == DISTANCE)
            return findDistance(0, 0, s->x + s->side / 2, s->y + s->side / 2);

        return 0;
    }

    case RECTANGLE:
    {
        Rectangle *r = (Rectangle *)shapePtr;

        if (propertyType == AREA)
            return r->width * r->height;

        if (propertyType == PERIMETER)
            return 2 * (r->width + r->height);

        if (propertyType == DISTANCE)
            return findDistance(0, 0, r->x + r->width / 2, r->y + r->height / 2);

        return 0;
    }

    default:
        printf("Unknown shape type\n");
        return 0;
    }
}

int main()
{
    int i;
    char *names[5] = {"Dot", "Line", "Triangle", "Square", "Rectangle"};

    /* allocate one of each shape */
    Dot *dot = (Dot *)malloc(sizeof(Dot));
    Line *line = (Line *)malloc(sizeof(Line));
    Triangle *triangle = (Triangle *)malloc(sizeof(Triangle));
    Square *square = (Square *)malloc(sizeof(Square));
    Rectangle *rectangle = (Rectangle *)malloc(sizeof(Rectangle));

    if (dot == NULL || line == NULL || triangle == NULL ||
        square == NULL || rectangle == NULL)
    {
        printf("Memory allocation failed\n");
        free(dot);
        free(line);
        free(triangle);
        free(square);
        free(rectangle);
        return 1;
    }

    dot->type = DOT;
    dot->x = 3;
    dot->y = 4;

    line->type = LINE;
    line->x1 = 0;
    line->y1 = 0;
    line->x2 = 6;
    line->y2 = 8;

    triangle->type = TRIANGLE;
    triangle->x1 = 0;
    triangle->y1 = 0;
    triangle->x2 = 4;
    triangle->y2 = 0;
    triangle->x3 = 0;
    triangle->y3 = 3;

    square->type = SQUARE;
    square->x = 1;
    square->y = 1;
    square->side = 4;

    rectangle->type = RECTANGLE;
    rectangle->x = 0;
    rectangle->y = 0;
    rectangle->width = 6;
    rectangle->height = 8;

    /* one array can hold all shapes because it stores void pointers */
    void *shapes[5] = {dot, line, triangle, square, rectangle};

    for (i = 0; i < 5; i++)
    {
        int type = *(int *)shapes[i];

        printf("%s\n", names[type]);
        printf("  Area                 : %.2f\n", calculateProperty(shapes[i], AREA));
        printf("  Perimeter / Length   : %.2f\n", calculateProperty(shapes[i], PERIMETER));
        printf("  Distance from origin : %.2f\n\n", calculateProperty(shapes[i], DISTANCE));
    }

    for (i = 0; i < 5; i++)
        free(shapes[i]);

    return 0;
}
