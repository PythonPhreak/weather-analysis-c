/*
 * Exercise Solution from Past Procedural Programming Exam
 * 
 * This program analyzes monthly weather data (temperature, humidity, rainfall)
 * and prints seasonal statistics. Intended for educational purposes and
 * sharing with classmates for reference.
 */

#include <stdio.h>
#include <string.h>

#define MONTHS 12

/* Struct to hold weather data for a month */
typedef struct {
    int month;
    double temp;
    double humidity;
    double rain;
} WeatherInfo;

/* Function declarations */
void portWeatherArray(WeatherInfo arr[], double data[][3]);
void analyzeWeatherArray(WeatherInfo arr[],
                         int *maxTempMonth,
                         int *maxHumMonth,
                         int *maxRainMonth);
void printSeasonData(WeatherInfo arr[], char season[]);

int main() {

    /* Monthly weather data: temp, humidity, rain */
    double weatherData[12][3] = {
        {5.4, 75.7, 37.7},
        {6.5, 73.1, 34.5},
        {9.8, 69.2, 29.3},
        {14.2, 64.8, 28.1},
        {19.3, 60.5, 32.0},
        {24.7, 55.4, 22.8},
        {27.1, 52.3, 17.4},
        {26.6, 53.1, 16.9},
        {22.4, 58.6, 25.7},
        {17.1, 65.2, 39.2},
        {11.3, 71.8, 45.6},
        {7.2, 74.9, 48.1}
    };

    WeatherInfo weatherArray[MONTHS];

    int maxTempMonth, maxHumMonth, maxRainMonth;
    char season[10];

    portWeatherArray(weatherArray, weatherData);

    analyzeWeatherArray(weatherArray,
                        &maxTempMonth,
                        &maxHumMonth,
                        &maxRainMonth);

    printf("Max temperature month: %d\n", maxTempMonth);
    printf("Max humidity month: %d\n", maxHumMonth);
    printf("Max rain month: %d\n\n", maxRainMonth);

    printf("Enter season (Winter, Spring, Summer, Fall): ");
    scanf("%s", season);

    printSeasonData(weatherArray, season);

    return 0;
}

/* Copy weather data from 2D array to struct array */
void portWeatherArray(WeatherInfo arr[], double data[][3]) {
    for (int i = 0; i < MONTHS; i++) {
        arr[i].month = i;
        arr[i].temp = data[i][0];
        arr[i].humidity = data[i][1];
        arr[i].rain = data[i][2];
    }
}

/* Analyze the array to find months with max temperature, humidity, and rainfall */
void analyzeWeatherArray(WeatherInfo arr[],
                         int *maxTempMonth,
                         int *maxHumMonth,
                         int *maxRainMonth) {

    *maxTempMonth = 0;
    *maxHumMonth = 0;
    *maxRainMonth = 0;

    for (int i = 1; i < MONTHS; i++) {

        if (arr[i].temp > arr[*maxTempMonth].temp)
            *maxTempMonth = i;

        if (arr[i].humidity > arr[*maxHumMonth].humidity)
            *maxHumMonth = i;

        if (arr[i].rain > arr[*maxRainMonth].rain)
            *maxRainMonth = i;
    }
}

/* Print data for a given season */
void printSeasonData(WeatherInfo arr[], char season[]) {

    int start, end;

    if (strcmp(season, "Winter") == 0) {
        start = 11; end = 1;
    } else if (strcmp(season, "Spring") == 0) {
        start = 2; end = 4;
    } else if (strcmp(season, "Summer") == 0) {
        start = 5; end = 7;
    } else if (strcmp(season, "Fall") == 0) {
        start = 8; end = 10;
    } else {
        printf("Invalid season\n");
        return;
    }

    printf("\nMonth Temp Humidity Rain\n");

    if (start <= end) {
        for (int i = start; i <= end; i++) {
            printf("%5d %5.1f %8.1f %6.1f\n",
                   arr[i].month,
                   arr[i].temp,
                   arr[i].humidity,
                   arr[i].rain);
        }
    } else {
        /* Handle Winter wrapping from December to January */
        printf("%5d %5.1f %8.1f %6.1f\n",
               arr[11].month, arr[11].temp,
               arr[11].humidity, arr[11].rain);

        for (int i = 0; i <= end; i++) {
            printf("%5d %5.1f %8.1f %6.1f\n",
                   arr[i].month,
                   arr[i].temp,
                   arr[i].humidity,
                   arr[i].rain);
        }
    }
}

