#include "src/client.hpp"

int main() {
    Client client;
    client.run();
}

//int main() {
//    LSystem tree("F");
//    tree.addRule('F', "F[+F]F[-F]");
//
//    TurtleInterpreter turtle(10.0f, 25.0f * 3.14159265f / 180.0f);
//
//    turtle.interpret(tree.generate(2));
//
//    ASCIIRenderer renderer(50, 25);
//
//    renderer.render(turtle.getBranches());
//    renderer.display();
//}
