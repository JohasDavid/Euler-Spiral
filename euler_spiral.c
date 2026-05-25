#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

#define STEPS 5
#define NUM_POINTS 15000
#define H 0.001
#define WIDTH 600
#define HEIGHT 600

typedef struct{
    double x, y;
}Point;

// simple mid-point integration
double integral (double a, double b, double (*f)(double) ){
    double current = a;
    double step = (b - a) / STEPS;
    double mid_step = step / 2.0;
    double integral = 0.0;

    for(current = a; current <= b; current += step){
        integral += f(current + mid_step) * (step);
    }
    return integral;
}

double cos_t_squared(double t){
    return cos((t * t)/2.0);
}

double sin_t_squared(double t){
    return sin((t * t)/2.0);
}

double cuadratica(double x){
    return x * x;
}

Point * compute_spiral(){
    Point * spiral = malloc(NUM_POINTS * sizeof(Point));
    double arc_len = H;
    double sum_x = 0;
    double sum_y = 0;
    for(int j = 0; j < NUM_POINTS; j++){
        
        
        sum_x += integral(arc_len * j, arc_len * (j + 1), cos_t_squared);
        sum_y += integral(arc_len * j, arc_len * (j + 1), sin_t_squared);

        spiral[j].x = sum_x;
        spiral[j].y = sum_y;

    }
    return spiral;

}

void draw_spiral(Point* spiral){

    for(int i = 0; i < NUM_POINTS; i++){
        double x = (spiral[i].x * 0.5  + 1)* WIDTH/2.0;
        double y = (-spiral[i].y * 0.5+ 1)* HEIGHT/2.0;
        double xx = (-spiral[i].x * 0.5 + 1)* WIDTH/2.0;
        double yy = (spiral[i].y * 0.5 + 1)* HEIGHT/2.0;
        DrawPixel(x, y, BLACK);
        DrawPixel(xx, yy, BLACK);
    }
}

int main(){
    Point * spiral = compute_spiral();
    InitWindow(WIDTH, HEIGHT, "Euler Spiral");

    SetTargetFPS(1);
    while(!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(WHITE);
            draw_spiral(spiral);
        EndDrawing();
    }
    free(spiral);
    return 0;
}