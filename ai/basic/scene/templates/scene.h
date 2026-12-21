// <scene_name>-scene.h
#ifndef <SCENE_NAME>_SCENE_H
#define <SCENE_NAME>_SCENE_H

namespace Boo {
    class Scene;
}

class <SceneName>Scene {
public:
    <SceneName>Scene();
    ~<SceneName>Scene();

    void create();
    void destroy();

private:
    Boo::Scene* m_scene;
};

#endif // <SCENE_NAME>_SCENE_H
