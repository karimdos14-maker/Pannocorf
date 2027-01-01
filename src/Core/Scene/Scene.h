#pragma once
#include <glm/glm.hpp>
#include <ostream>
#include <vector>
class Scene
{
public:
    Scene()
    {
        struct SceneStr
        {
            float sizeScene = 1000.0f;
            std::vector<glm::vec3> positions;
        };
    };
    ~Scene();

private:
};