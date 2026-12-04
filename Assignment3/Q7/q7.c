#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DOT 0
#define LINE 1
#define AREA 0
#define PERIMETER 1
#define DISTANCE 2

typedef struct
{
    int type; 
    double x;
    double y;
} Dot;

typedef struct
{
    int type; 
    double x1, y1;
    double x2, y2;
} Line;

double findDistance(double x1, double y1, double x2, double y2)
{
    double dx = x2 - x1;
    double dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

float calculateProperty(void *shapePtr, int propertyType)
{
    int type = *(int *)shapePtr;

    switch (type)
    {
    case DOT:
    {
        Dot *d = (Dot *)shapePtr;

        if (propertyType == DISTANCE)
            return findDistance(0, 0, d->x, d->y);

        return 0;
    }

    case LINE:
    {
        Line *l = (Line *)shapePtr;

        if (propertyType == PERIMETER)
            return findDistance(l->x1, l->y1, l->x2, l->y2);

        if (propertyType == DISTANCE)
            return findDistance(0, 0, (l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2);

        return 0;
    }

    default:
        printf("Unknown shape type\n");
        return 0;
    }
}

double findTurn(Dot a, Dot b, Dot c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

int samePoint(Dot a, Dot b)
{
    return a.x == b.x && a.y == b.y;
}

Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount)
{
    int i;
    int start = 0;
    *hullEdgeCount = 0;

    Line *hull = (Line *)malloc(n * sizeof(Line));
    if (hull == NULL)
        return NULL;

    for (i = 1; i < n; i++)
    {
        if (points[i].x < points[start].x ||
            (points[i].x == points[start].x && points[i].y < points[start].y))
            start = i;
    }

    int current = start;

    do
    {
        int next = -1;

        for (i = 0; i < n; i++)
        {
            if (samePoint(points[i], points[current]))
                continue;

            if (next == -1)
            {
                next = i;
                continue;
            }

            double turn = findTurn(points[current], points[next], points[i]);

            if (turn < -1e-9)
            {
                next = i;
            }
            else if (turn <= 1e-9 &&
                     findDistance(points[current].x, points[current].y, points[i].x, points[i].y) >
                     findDistance(points[current].x, points[current].y, points[next].x, points[next].y))
            {
                next = i;
            }
        }

        if (next == -1)
            break;

        hull[*hullEdgeCount].type = LINE;
        hull[*hullEdgeCount].x1 = points[current].x;
        hull[*hullEdgeCount].y1 = points[current].y;
        hull[*hullEdgeCount].x2 = points[next].x;
        hull[*hullEdgeCount].y2 = points[next].y;
        (*hullEdgeCount)++;

        current = next;

    } while (!samePoint(points[current], points[start]) && *hullEdgeCount < n);

    return hull;
}

int main()
{
    int n, i;

    FILE *file = fopen("points.txt", "r");
    if (file == NULL)
    {
        printf("Could not open points.txt\n");
        return 1;
    }

    if (fscanf(file, "%d", &n) != 1 || n < 3)
    {
        printf("N must be 3 or more\n");
        fclose(file);
        return 1;
    }

    Dot *points = (Dot *)malloc(n * sizeof(Dot));
    if (points == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(file);
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        points[i].type = DOT;

        if (fscanf(file, "%lf,%lf", &points[i].x, &points[i].y) != 2)
        {
            printf("Could not read point %d\n", i + 1);
            free(points);
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    int edgeCount = 0;
    Line *hull = computeConvexHull(points, n, &edgeCount);
    if (hull == NULL)
    {
        printf("Memory allocation failed\n");
        free(points);
        return 1;
    }

    double perimeter = 0;

    printf("Convex hull edges:\n");

    for (i = 0; i < edgeCount; i++)
    {
        float length = calculateProperty(&hull[i], PERIMETER);
        perimeter += length;

        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)   Length = %.4f\n",
               i + 1, hull[i].x1, hull[i].y1, hull[i].x2, hull[i].y2, length);
    }

    printf("Total perimeter = %.4f\n", perimeter);

    free(points);
    free(hull);

    return 0;
}
