#include "Renderer.h"
#include "Environment.h"

int main() {
    Renderer renderer(700, 700, "SurvivalAI");
    Environment environment;
    environment.print();
    renderer.Run(environment);
    return 0;
}
