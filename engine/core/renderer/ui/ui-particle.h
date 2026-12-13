#pragma once
#include <string>
#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include "ui-renderer.h"
#include "core/math/color.h"
#include "core/math/vec3.h"
#include "core/math/mat4.h"
#include "core/math/size.h"
#include "core/math/quat.h"
#include "core/math/color.h"
#include "core/component/component-register.h"
namespace Boo
{
    class Node;
    class Camera;
    class MaterialAsset;
    class TextureAsset;
    class MeshAsset;
    /**
     * @brief 粒子发射形状
     */
    enum class EmitterShape
    {
        /**
         * @brief 点发射
         */
        Point = 0,
        /**
         * @brief 圆发射
         */
        Circle = 1,
    };
    /**
     * @brief 粒子发射形状
     */
    enum class EmitterMode
    {
        /**
         * @brief 发散：粒子从中心向外扩散
         */
        Divergent = 0,
        // /**
        //  * @brief 收敛：粒子从外向中心聚集
        //  */
        // Convergent = 1,
    };

    /**
     * @brief 粒子节点
     */
    struct ParticleNode
    {
        /**
         * @brief 是否激活
         */
        bool isActive;
        /**
         * @brief 生命时间
         */
        float lifeTime;
        /**
         * @brief 粒子速度
         */
        float speed;
        /**
         * @brief 粒子角度
         */
        float startAngle;
        /**
         * @brief 结束角度
         */
        float rotation;
        /**
         * @brief 粒子大小
         */
        float startSize;
        /**
         * @brief 结束大小
         */
        float endSize;
        /**
         * @brief 开始位置
         */
        Vec3 startPosition;
        /**
         * @brief 移动方向
         */
        Vec3 moveDirection;
        /**
         * @brief 开始颜色
         */
        Color startColor;
        /**
         * @brief 结束颜色
         */
        Color endColor;
        /**
         * @brief 发射模式
         */
        EmitterMode emitterMode;

        /**
         * @brief 当前粒子运行时间
         */
        float currentTime;
        /**
         * @brief 当前进度
         */
        float currentProgress;
        /**
         * @brief 当前大小
         */
        Size currentSize;
        /**
         * @brief 当前角度
         */
        Vec3 currentAngle;
        /**
         * @brief 当前位置
         */
        Vec3 currentPosition;
        /**
         * @brief 当前颜色
         */
        Color currentColor;
        /**
         * @brief 变换矩阵
         */
        Mat4 transformMatrix;
    };

    class UIParticle : public UIRenderer
    {
    private:
        std::mt19937 _rng; // 每个粒子有自己的随机生成器
        /**
         * @brief 精灵的材质
         */
        MaterialAsset *_materialAsset;
        /**
         * @brief 精灵的纹理
         */
        TextureAsset *_textureAsset;
        /**
         * @brief 精灵的网格
         */
        MeshAsset *_meshAsset;
        Vec3 _globalScale;
        Quat _globalRotation;

        void _createDefaultMaterial();
        void _createDefaultMesh();
    private:
        /**
         * @brief 是否自动播放
         */
        bool _autoPlay;
        /**
         * @brief 是否循环播放
         */
        bool _isLoop;
        /**
         * @brief 粒子空间节点
         */
        Node2D* _spaceNode;
        /**
         * @brief 粒子持续时间
         */
        float _duration;
        /**
         * @brief 开始延迟时间
         */
        float _startDelay;
        /**
         * @brief 开始速度
         */
        float _startSpeed[2];
        /**
         * @brief 圆发射半径
         */
        float _radius;
        /**
         * @brief 生命时间
         */
        float _lifeTime[2];
        /**
         * @brief 发射速率
         * 单位:粒子/秒
         */
        int _emissionRate;
        /**
         * @brief 总粒子数量
         */
        int _totalParticle;
        /**
         * @brief 开始颜色
         */
        Color _startColor[2];
        /**
         * @brief 结束颜色
         */
        Color _endColor[2];
        /**
         * @brief 开始大小
         */
        float _startSize[2];
        /**
         * @brief 结束大小
         */
        float _endSize[2];

        /**
         * @brief 开始角度
         */
        float _startAngle[2];
        /**
         * @brief 角度旋转偏移
         */
        float _rotation[2];
        /**
         * @brief 发射形状
         */
        EmitterShape _emitterShape;
        /**
         * @brief 发射模式
         */
        EmitterMode _emitterMode;

    private:
        /**
         * @brief 当前时间
         */
        float _currentTime;
        /**
         * @brief 当前进度
         */
        float _currentProgress;
        /**
         * @brief 当前延迟时间
         */
        float _currentStartDelay;
        /**
         * @brief 创建粒子间隔
         */
        float _currentCreateInterval;
        /**
         * @brief 当前粒子数量
         */
        int _currentParticleCount;

        bool _isPlaying;

        std::vector<ParticleNode> _particleNodes;
        void _createParticle(float deltaTime);
        ParticleNode& _getParticleNode();
        void _updateParticle(float deltaTime);
        float _getSpeed();
        float _getLifeTime();
        float _getStartAngle();
        float _getRotationOffset();
        float _getStartSize();
        float _getEndSize();
        Vec3 _getStartPosition();
        Vec3 _getMoveDirection(Vec3 &startPosition);
        Color _getStartColor();
        Color _getEndColor();
        float _getRandom(float min, float max);

    public:
        UIParticle(std::string name, Node *node, std::string uuid = "");
        ~UIParticle() override;

    public:
        void OnAwake() override;
        void OnEnable() override;

        void Update(float deltaTime) override;
        void LateUpdate(float deltaTime) override;
        void Render(Camera *camera) override;
        void lateRender(Camera *camera);
        void OnDisable() override;
        void OnDestroy() override;
       
        
        /**
         * @brief 设置是否自动播放
         */
        void setAutoPlay(bool autoPlay);
        bool getAutoPlay() const;
         /**
         * @brief 设置是否循环播放
         */
        void setIsLoop(bool isLoop);
        bool getIsLoop() const;
        /**
         * @brief 设置粒子空间节点
         */
        void setSpaceNode(Node2D* spaceNode);
        Node2D* getSpaceNode() const;
        /**
         * @brief 设置是否循环播放
         */
        void setEmitterMode(EmitterMode emitterMode);
        EmitterMode getEmitterMode() const;
        /**
         * @brief 设置发射形状
         */
        void setEmitterShape(EmitterShape emitterShape);
        EmitterShape getEmitterShape() const;
        
        /**
         * @brief 设置开始延迟时间
         */
        void setStartDelay(float startDelay);
        float getStartDelay() const;
        /**
         * @brief 设置生命时间
         */
        void setLifeTime(float minLifeTime, float maxLifeTime);
        float *getLifeTime();
        /**
         * @brief 设置发射速率
         */
        void setEmissionRate(int emissionRate);
        int getEmissionRate() const;
        /**
         * @brief 设置总粒子数量
         */
        void setTotalParticle(int totalParticle);
        int getTotalParticle();
        /**
         * @brief 设置开始颜色
         */
        void setStartColor(Color minColor, Color maxColor);
        Color *getStartColor();
        /**
         * @brief 设置结束颜色
         */
        void setEndColor(Color minColor, Color maxColor);
        Color *getEndColor();
        /**
         * @brief 设置开始大小
         */
        void setStartSize(float minSize, float maxSize);
        float *getStartSize();
        /**
         * @brief 设置结束大小
         */
        void setEndSize(float minSize, float maxSize);
        float *getEndSize();
        /**
         * @brief 设置开始速度
         */
        void setStartSpeed(float minSpeed, float maxSpeed);
        float *getStartSpeed();
        /**
         * @brief 设置开始角度
         */
        void setStartAngle(float minAngle, float maxAngle);
        float *getStartAngle();
        /**
         * @brief 设置结束角度
         */
        void setRotation(float minRotation, float maxRotation);
        float *getRotation();
        /**
         * @brief 设置持续时间
         */
        void setDuration(float duration);
        float getDuration();

        /**
         * @brief 设置渲染器的纹理
         *
         * @param texture
         */
        void setTexture(std::string texture);
        void setTexture(TextureAsset* texture);

        /**
         * @brief 播放粒子系统
         */
        void play();
        void stop();
    };
    REGISTER_COMPONENT(UIParticle,"UI Particle Component");
}