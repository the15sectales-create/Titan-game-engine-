
#pragma once

#include <GLES3/gl3.h>

namespace titan {

class Shader {
public:
    Shader() = default;
    ~Shader();

    bool create(
        const char* vertexSource,
        const char* fragmentSource
    );

    void use() const;
    void destroy();

    GLuint getProgram() const;

private:
    GLuint program_ = 0;

    GLuint compileShader(
        GLenum type,
        const char* source
    );
};

}
