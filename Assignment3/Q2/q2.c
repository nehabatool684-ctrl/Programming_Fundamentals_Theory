#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.141
void fft1D(float *real, float *imag, int N)
{
    int i;
    int half = N / 2;

    /* base case: one number is already its own FFT */
    if (N == 1)
        return;

    float *evenReal = (float *)malloc(half * sizeof(float));
    float *evenImag = (float *)malloc(half * sizeof(float));
    float *oddReal = (float *)malloc(half * sizeof(float));
    float *oddImag = (float *)malloc(half * sizeof(float));

    if (evenReal == NULL || evenImag == NULL || oddReal == NULL || oddImag == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    for (i = 0; i < half; i++)
    {
        evenReal[i] = real[2 * i];
        evenImag[i] = imag[2 * i];
        oddReal[i] = real[2 * i + 1];
        oddImag[i] = imag[2 * i + 1];
    }

    fft1D(evenReal, evenImag, half);
    fft1D(oddReal, oddImag, half);

    for (i = 0; i < half; i++)
    {
        float angle = -2 * PI * i / N;
        float c = cos(angle);
        float s = sin(angle);

        float tempReal = c * oddReal[i] - s * oddImag[i];
        float tempImag = c * oddImag[i] + s * oddReal[i];

        real[i] = evenReal[i] + tempReal;
        imag[i] = evenImag[i] + tempImag;
        real[i + half] = evenReal[i] - tempReal;
        imag[i + half] = evenImag[i] - tempImag;
    }

    free(evenReal);
    free(evenImag);
    free(oddReal);
    free(oddImag);
}

void fft2D(float **realSheet, float **imagSheet, int N)
{
    int row, col;

    for (row = 0; row < N; row++)
        fft1D(realSheet[row], imagSheet[row], N);

    float *colReal = (float *)malloc(N * sizeof(float));
    float *colImag = (float *)malloc(N * sizeof(float));

    if (colReal == NULL || colImag == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    for (col = 0; col < N; col++)
    {
        for (row = 0; row < N; row++)
        {
            colReal[row] = realSheet[row][col];
            colImag[row] = imagSheet[row][col];
        }

        fft1D(colReal, colImag, N);

        for (row = 0; row < N; row++)
        {
            realSheet[row][col] = colReal[row];
            imagSheet[row][col] = colImag[row];
        }
    }

    free(colReal);
    free(colImag);
}

float ***createVolume(int N)
{
    int z, y;
    float *block = (float *)calloc((size_t)N * N * N, sizeof(float));
   
    float ***volume = (float ***)malloc(N * sizeof(float **));

    float **rows = (float **)malloc((size_t)N * N * sizeof(float *));

    if (block == NULL || volume == NULL || rows == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    for (z = 0; z < N; z++)
    {
        volume[z] = &rows[z * N];

        for (y = 0; y < N; y++)
            volume[z][y] = &block[((size_t)z * N + y) * N];
    }

    return volume;
}

void freeVolume(float ***volume)
{
    free(volume[0][0]); /* the 1D data block */
    free(volume[0]);    /* the row pointers */
    free(volume);       /* the sheet pointers */
}

void transpose(float ***oldVolume, float ***newVolume, int N)
{
    int x, y, z;

    for (z = 0; z < N; z++)
        for (y = 0; y < N; y++)
            for (x = 0; x < N; x++)
                newVolume[z][y][x] = oldVolume[x][y][z];
}

int main()
{
    int N, x, y, z;

    FILE *file = fopen("grid3d.txt", "r");
    if (file == NULL)
    {
        printf("Could not open grid3d.txt\n");
        return 1;
    }

    if (fscanf(file, "%d", &N) != 1 || N <= 0 || (N & (N - 1)) != 0)
    {
        printf("N must be a power of 2\n");
        fclose(file);
        return 1;
    }

    float ***real = createVolume(N);
    float ***imag = createVolume(N); 

    for (z = 0; z < N; z++)
        for (y = 0; y < N; y++)
            for (x = 0; x < N; x++)
                if (fscanf(file, "%f", &real[z][y][x]) != 1)
                {
                    printf("Not enough values in the file\n");
                    fclose(file);
                    freeVolume(real);
                    freeVolume(imag);
                    return 1;
                }

    fclose(file);
    for (z = 0; z < N; z++)
        fft2D(real[z], imag[z], N);

    float ***newReal = createVolume(N);
    float ***newImag = createVolume(N);

    transpose(real, newReal, N);
    transpose(imag, newImag, N);

    for (z = 0; z < N; z++)
        for (y = 0; y < N; y++)
            fft1D(newReal[z][y], newImag[z][y], N);

    printf("Magnitude of frequency slice z = 0:\n");

    for (y = 0; y < N; y++)
    {
        for (x = 0; x < N; x++)
        {
            float a = newReal[x][y][0];
            float b = newImag[x][y][0];
            printf("%10.4f ", sqrt(a * a + b * b));
        }
        printf("\n");
    }

    freeVolume(real);
    freeVolume(imag);
    freeVolume(newReal);
    freeVolume(newImag);

    return 0;
}
