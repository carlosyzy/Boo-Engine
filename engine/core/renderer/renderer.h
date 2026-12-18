#pragma once
#include "core/component/component.h"
namespace Boo
{
    class Node;
    class Camera;
    class MaterialAsset;
    class TextureAsset;
    class MeshAsset;
    class Renderer : public Component
    {
    public:
        Renderer(std::string name, Node* node, std::string uuid = "");
        void OnAwake() override;
        void OnEnable() override;
        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        virtual void Render(Camera *camera);
        void OnDisable() override;
        void OnDestroy() override;

        ~Renderer() override;
    };
}
