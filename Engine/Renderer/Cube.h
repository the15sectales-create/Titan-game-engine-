
#pragma once

#include <GLES3/gl3.h>

namespace titan {

class Cube {
public:
    Cube() = default;
    ~Cube();

    bool initialize();
    void draw() const;
    void destroy();

private:
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint ebo_ = 0;
    bool initialized_ = false;
};

}
