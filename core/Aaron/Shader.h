#ifndef SHADER_H
#define SHADER_H
//#include <glad/glad.h>

#include <string>
#include <glm/gtc/type_ptr.hpp>
#include <glm/glm.hpp>

class Shader
{
public:
    unsigned int ID;

    // Constructor declaration only
    Shader(const char* vertexPath, const char* fragmentPath);

    // Method declarations only
    void use();
    void setBool(const std::string& name, bool value) const;
    void setInt(const std::string& name, int value) const;
    void setFloat(const std::string& name, float value) const;
    void setMat4(const std::string& name, const glm::mat4& mat) const;
    void setVec3ID(const std::string& name, const glm::vec3& value) const;
    void setVec3(const std::string& name, float x, float y, float z) const;
    void setMat3(const std::string& name, const glm::mat3& mat) const;
    void setVec2ID(const std::string& name, const glm::vec2& value) const;
    void setVec2(const std::string& name, float x, float y) const;

private:
    void checkCompileErrors(unsigned int shader, std::string type);
};
#endif
