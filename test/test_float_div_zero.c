// Test floating point divide by zero

float float_div(float a, float b) {
    return a / b;
}

int main() {
    float x = 10.5;
    float y = 0.0;
    float result = float_div(x, y);
    printf("Result: %f\n", result);
    return 0;
}
