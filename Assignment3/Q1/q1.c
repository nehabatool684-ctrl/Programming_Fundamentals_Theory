//Programmer: Syeda Neha Batool Jaffri
//date: 28/nov/2026
//section:BDS-1A
//Roll:26k-2522

#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdlib.h>

int **makeGrid(int n);
void deleteGrid(int **grid, int n);
int countNeighbors(int **grid, int n, int row, int col);
void showGrid(int **grid, int n);

int main(int argc, char *argv[])
{
    FILE *fp;
    int n, gens;
    int i, j, g;
    int count;
    int **oldGrid;
    int **newGrid;
    int **temp;

    // check if file name is given
    if (argc != 2)
    {
        printf("Usage: %s <input_filename>\n", argv[0]);
        return 1;
    }

    // open the file
    fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        printf("Error opening file\n");
        return 1;
    }

    // read size of grid and number of generations
    if (fscanf(fp, "%d %d", &n, &gens) != 2)
    {
        printf("Error: wrong file format\n");
        fclose(fp);
        return 1;
    }

    oldGrid = makeGrid(n);
    newGrid = makeGrid(n);

    // read the grid from file
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (fscanf(fp, "%d", &oldGrid[i][j]) != 1)
            {
                printf("Error: not enough data in file\n");
                deleteGrid(oldGrid, n);
                deleteGrid(newGrid, n);
                fclose(fp);
                return 1;
            }
        }
    }
    fclose(fp);

    printf("Initial Generation (0):\n");
    showGrid(oldGrid, n);

    for (g = 1; g <= gens; g++)
    {
        for (i = 0; i < n; i++)
        {
            for (j = 0; j < n; j++)
            {
                count = countNeighbors(oldGrid, n, i, j);

                if (oldGrid[i][j] == 1)
                {
                    // live cell stays alive with 2 or 3 neighbors
                    if (count == 2 || count == 3)
                        newGrid[i][j] = 1;
                    else
                        newGrid[i][j] = 0;
                }
                else
                {
                    // dead cell becomes alive with 3 neighbors
                    if (count == 3)
                        newGrid[i][j] = 1;
                    else
                        newGrid[i][j] = 0;
                }
            }
        }

        // swap the two grids
        temp = oldGrid;
        oldGrid = newGrid;
        newGrid = temp;

        printf("\nGeneration %d:\n", g);
        showGrid(oldGrid, n);
    }

    deleteGrid(oldGrid, n);
    deleteGrid(newGrid, n);

    return 0;
}

// make an n x n grid
int **makeGrid(int n)
{
    int i;
    int **grid;

    grid = (int **)malloc(n * sizeof(int *));
    if (grid == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    for (i = 0; i < n; i++)
    {
        grid[i] = (int *)malloc(n * sizeof(int));
        if (grid[i] == NULL)
        {
            printf("Memory allocation failed\n");
            exit(1);
        }
    }

    return grid;
}

// free the memory of grid
void deleteGrid(int **grid, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        free(grid[i]);
    }
    free(grid);
}

// count live cells around one cell
int countNeighbors(int **grid, int n, int row, int col)
{
    int i, j;
    int count = 0;

    for (i = row - 1; i <= row + 1; i++)
    {
        for (j = col - 1; j <= col + 1; j++)
        {
            // stay inside the grid
            if (i >= 0 && i < n && j >= 0 && j < n)
            {
                // do not count the cell itself
                if (i != row || j != col)
                {
                    count = count + grid[i][j];
                }
            }
        }
    }

    return count;
}

// print the grid
void showGrid(int **grid, int n)
{
    int i, j;

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}
