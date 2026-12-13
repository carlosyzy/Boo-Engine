#include "ui-particle.h"
#include "boo.h"
#include "log.h"
#include "core/scene/node-2d.h"
#include "core/renderer/camera.h"
#include "core/asset/asset-manager.h"
#include "core/asset/texture-asset.h"
#include "core/asset/mesh-asset.h"
#include "core/asset/material-asset.h"
#include "core/gfx/gfx.h"
#include "core/gfx/gfx-manager.h"
#include "core/gfx/base/gfx-mesh.h"
#include "core/gfx/base/gfx-material.h"
namespace Boo
{
    UIParticle::UIParticle(std::string name, Node *node, std::string uuid)
        : UIRenderer(name, node, uuid),
          _autoPlay(true),
          _isLoop(true),
          _spaceNode(nullptr),
          _totalParticle(50),
          _duration(0.2f),
          _startDelay{0.0f},
          _lifeTime{1.0f, 2.0f},
          _emissionRate{100},
          _startColor{Color(1.0f, 1.0f, 1.0f, 1.0f), Color(1.0f, 1.0f, 1.0f, 1.0f)},
          _endColor{Color(0.0f, 0.0f, 0.0f, 0.0f), Color(1.0f, 1.0f, 1.0f, 0.0f)},
          _startSize{50.0f, 80.0f},
          _endSize{2.0f, 5.0f},
          _startSpeed{150.0f, 300.0f},
          _startAngle{0.0f, 0.0f},
          _rotation{0.0f, 0.0f},
          _radius{10.0f},
          _emitterShape(EmitterShape::Point),
          _emitterMode(EmitterMode::Divergent),
          _rng(std::random_device{}()),
          _currentTime(0.0f),
          _currentProgress(0.0f),
          _currentStartDelay(0.0f),
          _currentCreateInterval(0.0f),
          _currentParticleCount(0),
          _globalScale(1.0f, 1.0f, 1.0f),
          _globalRotation(0.0f, 0.0f, 0.0f, 1.0f)

    {
        this->_particleNodes.reserve(500);
        // 默认纹理
        this->_textureAsset = nullptr;
        this->_materialAsset = nullptr;
        this->_meshAsset = nullptr;
        // 默认UI材质
        this->_createDefaultMaterial();
        // 默认UI网格
        this->_createDefaultMesh();
    }
    void UIParticle::_createDefaultMaterial()
    {
        MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UI));
        this->_materialAsset = assetManager->cloneMaterial(mtl);
        // 设置默认贴图
        this->_materialAsset->setTexture(AssetBuiltinTexture::Particle);
    }

    void UIParticle::_createDefaultMesh()
    {
        this->_meshAsset = dynamic_cast<MeshAsset *>(assetManager->getAsset(AssetBuiltinMesh::UI));
    }
    void UIParticle::OnAwake()
    {
        UIRenderer::OnAwake();
        if (this->_autoPlay)
        {
            this->play();
        }
    }
    void UIParticle::OnEnable()
    {
        UIRenderer::OnEnable();
    }
    void UIParticle::setEmitterMode(EmitterMode emitterMode)
    {
        this->_emitterMode = emitterMode;
    }
    EmitterMode UIParticle::getEmitterMode() const
    {
        return this->_emitterMode;
    }
    /**
     * @brief 设置发射形状
     */
    void UIParticle::setEmitterShape(EmitterShape emitterShape)
    {
        this->_emitterShape = emitterShape;
    }
    EmitterShape UIParticle::getEmitterShape() const
    {
        return this->_emitterShape;
    }
    /**
     * @brief 设置是否自动播放
     */
    void UIParticle::setAutoPlay(bool autoPlay)
    {
        this->_autoPlay = autoPlay;
    }
    bool UIParticle::getAutoPlay() const
    {
        return this->_autoPlay;
    }
    /**
     * @brief 设置是否循环播放
     */
    void UIParticle::setIsLoop(bool isLoop)
    {
        this->_isLoop = isLoop;
    }
    bool UIParticle::getIsLoop() const
    {
        return this->_isLoop;
    }
    /**
     * @brief 设置粒子空间节点
     */
    void UIParticle::setSpaceNode(Node2D *spaceNode)
    {
        this->_spaceNode = spaceNode;
    }
    Node2D *UIParticle::getSpaceNode() const
    {
        return this->_spaceNode;
    }
    /**
     * @brief 设置开始延迟时间
     */
    void UIParticle::setStartDelay(float startDelay)
    {
        this->_startDelay = startDelay;
    }
    float UIParticle::getStartDelay() const
    {
        return this->_startDelay;
    }
    /**
     * @brief 设置生命时间
     */
    void UIParticle::setLifeTime(float minLifeTime, float maxLifeTime)
    {
        this->_lifeTime[0] = minLifeTime;
        this->_lifeTime[1] = maxLifeTime;
    }
    float *UIParticle::getLifeTime()
    {
        return this->_lifeTime;
    }
    /**
     * @brief 设置发射速率
     */
    void UIParticle::setEmissionRate(int emissionRate)
    {
        this->_emissionRate = emissionRate;
    }
    int UIParticle::getEmissionRate() const
    {
        return this->_emissionRate;
    }
    /**
     * @brief 设置总粒子数量
     */
    void UIParticle::setTotalParticle(int totalParticle)
    {
        this->_totalParticle = totalParticle;
    }
    int UIParticle::getTotalParticle()
    {
        return this->_totalParticle;
    }
    /**
     * @brief 设置开始颜色
     */
    void UIParticle::setStartColor(Color minColor, Color maxColor)
    {
        this->_startColor[0] = minColor;
        this->_startColor[1] = maxColor;
    }
    Color *UIParticle::getStartColor()
    {
        return this->_startColor;
    }
    /**
     * @brief 设置结束颜色
     */
    void UIParticle::setEndColor(Color minColor, Color maxColor)
    {
        this->_endColor[0] = minColor;
        this->_endColor[1] = maxColor;
    }
    Color *UIParticle::getEndColor()
    {
        return this->_endColor;
    }
    /**
     * @brief 设置开始大小
     */
    void UIParticle::setStartSize(float minSize, float maxSize)
    {
        this->_startSize[0] = minSize;
        this->_startSize[1] = maxSize;
    }
    float *UIParticle::getStartSize()
    {
        return this->_startSize;
    }
    /**
     * @brief 设置结束大小
     */
    void UIParticle::setEndSize(float minSize, float maxSize)
    {
        this->_endSize[0] = minSize;
        this->_endSize[1] = maxSize;
    }
    float *UIParticle::getEndSize()
    {
        return this->_endSize;
    }
    /**
     * @brief 设置开始速度
     */
    void UIParticle::setStartSpeed(float minSpeed, float maxSpeed)
    {
        this->_startSpeed[0] = minSpeed;
        this->_startSpeed[1] = maxSpeed;
    }
    float *UIParticle::getStartSpeed()
    {
        return this->_startSpeed;
    }
    /**
     * @brief 设置开始角度
     */
    void UIParticle::setStartAngle(float minAngle, float maxAngle)
    {
        this->_startAngle[0] = minAngle;
        this->_startAngle[1] = maxAngle;
    }
    float *UIParticle::getStartAngle()
    {
        return this->_startAngle;
    }
    /**
     * @brief 设置结束角度
     */
    void UIParticle::setRotation(float minRotation, float maxRotation)
    {
        this->_rotation[0] = minRotation;
        this->_rotation[1] = maxRotation;
    }
    float *UIParticle::getRotation()
    {
        return this->_rotation;
    }
    /**
     * @brief 设置持续时间
     */
    void UIParticle::setDuration(float duration)
    {
        this->_duration = duration;
    }
    float UIParticle::getDuration()
    {
        return this->_duration;
    }
    void UIParticle::setTexture(std::string path)
    {
        TextureAsset *texture = dynamic_cast<TextureAsset *>(assetManager->getAsset(path, true));
        this->setTexture(texture);
    }
    void UIParticle::setTexture(TextureAsset *texture)
    {
        this->_textureAsset = texture;
        if (this->_materialAsset == nullptr)
        {
            return;
        }
        this->_materialAsset->setTexture(texture);
    }
    /**
     * @brief 播放粒子
     */
    void UIParticle::play()
    {
        this->_currentTime = 0.0f;
        this->_currentStartDelay = this->_startDelay;
        this->_currentCreateInterval = 0;
        this->_currentParticleCount = 0;
        this->_isPlaying = true;
    }
    void UIParticle::stop()
    {
    }

    void UIParticle::Update(float deltaTime)
    {
        UIRenderer::Update(deltaTime);
    }
    void UIParticle::LateUpdate(float deltaTime)
    {
        UIRenderer::LateUpdate(deltaTime);
        this->_createParticle(deltaTime);
        this->_updateParticle(deltaTime);
    }

    void UIParticle::_createParticle(float deltaTime)
    {
        if (!this->_isPlaying)
        {
            return;
        }
        // 更新当前时间
        this->_currentTime += deltaTime;
        if (this->_currentTime > this->_duration)
        {
            this->_isPlaying = false;
            if (this->_isLoop)
            {
                this->play();
            }
            return;
        }

        // 更新当前延迟时间
        this->_currentStartDelay -= deltaTime;
        if (this->_currentStartDelay > 0.0f)
        {
            return;
        }
        if (this->_currentParticleCount >= this->_totalParticle)
        {
            return;
        }
        // 更新当前进度
        this->_currentProgress = this->_currentTime / this->_duration;
        this->_currentCreateInterval += deltaTime;
        float createInterval = 1.0f / this->_emissionRate;
        while (this->_currentCreateInterval >= createInterval)
        {
            this->_currentCreateInterval -= createInterval;
            ParticleNode &particleNode = this->_getParticleNode();

            particleNode.transformMatrix = Mat4::identity();
            particleNode.isActive = true;
            particleNode.currentTime = 0.0f;
            particleNode.emitterMode = this->_emitterMode;
            particleNode.lifeTime = this->_getLifeTime();
            particleNode.speed = this->_getSpeed();
            // 旋转
            particleNode.startAngle = this->_getStartAngle();
            particleNode.rotation = this->_getRotationOffset();
            particleNode.currentAngle.set(0, 0, particleNode.startAngle);
            // 大小
            particleNode.startSize = this->_getStartSize();
            particleNode.endSize = this->_getEndSize();
            particleNode.currentSize.set(particleNode.startSize, particleNode.startSize);
            // 位置
            particleNode.startPosition = this->_getStartPosition();
            particleNode.moveDirection = this->_getMoveDirection(particleNode.startPosition);
            particleNode.currentPosition.set(particleNode.startPosition);
            // 颜色
            particleNode.startColor = this->_getStartColor();
            particleNode.endColor = this->_getEndColor();
            particleNode.currentColor.set(particleNode.startColor);
            this->_currentParticleCount++;
            if (this->_currentParticleCount >= this->_totalParticle)
            {
                break;
            }
        }
    }
    ParticleNode &UIParticle::_getParticleNode()
    {
        for (int i = 0; i < this->_particleNodes.size(); i++)
        {
            if (!this->_particleNodes[i].isActive)
            {
                return this->_particleNodes[i];
            }
        }
        ParticleNode particleNode{};
        this->_particleNodes.push_back(particleNode);
        return this->_particleNodes[this->_particleNodes.size() - 1];
    }
    void UIParticle::_updateParticle(float deltaTime)
    {
        for (int i = 0; i < this->_particleNodes.size(); i++)
        {
            ParticleNode &particleNode = this->_particleNodes[i];
            if (!particleNode.isActive)
            {
                continue;
            }
            particleNode.currentTime += deltaTime;
            if (particleNode.currentTime >= particleNode.lifeTime)
            {
                particleNode.isActive = false;
                continue;
            }
            // 更新当前进度
            particleNode.currentProgress = particleNode.currentTime / particleNode.lifeTime;
            // 更新当前位置
            float moveX = particleNode.moveDirection.getX() * particleNode.speed * deltaTime;
            float moveY = particleNode.moveDirection.getY() * particleNode.speed * deltaTime;
            Vec3 dis(moveX, moveY, 0);
            particleNode.currentPosition.add(dis);
            // 更新当前尺寸
            float size = std::lerp(particleNode.startSize, particleNode.endSize, particleNode.currentProgress);
            particleNode.currentSize.set(size, size);
            // 更新当前角度
            float angle = particleNode.currentAngle.getZ();
            float rotation = particleNode.rotation;
            particleNode.currentAngle.set(0, 0, angle + rotation);
            // 更新当前颜色
            Color::lerp(particleNode.startColor, particleNode.endColor, particleNode.currentProgress, particleNode.currentColor);
        }
    }

    float UIParticle::_getLifeTime()
    {
        return this->_getRandom(this->_lifeTime[0], this->_lifeTime[1]);
    }
    float UIParticle::_getSpeed()
    {
        return this->_getRandom(this->_startSpeed[0], this->_startSpeed[1]);
    }
    float UIParticle::_getStartAngle()
    {
        return this->_getRandom(this->_startAngle[0], this->_startAngle[1]);
    }
    float UIParticle::_getRotationOffset()
    {
        return this->_getRandom(this->_rotation[0], this->_rotation[1]);
    }
    float UIParticle::_getStartSize()
    {
        return this->_getRandom(this->_startSize[0], this->_startSize[1]);
    }
    float UIParticle::_getEndSize()
    {
        return this->_getRandom(this->_endSize[0], this->_endSize[1]);
    }
    Vec3 UIParticle::_getStartPosition()
    {
        Vec3 startPosition{0, 0, 0};
        const Vec3 &worldPosition = this->_node2D->getWorldPosition();
        if (this->_emitterShape == EmitterShape::Point)
        {
            startPosition.set(worldPosition.getX(), worldPosition.getY(), 0);
        }
        else if (this->_emitterShape == EmitterShape::Circle)
        {
            // 圆发射
            float radius = this->_getRandom(0.01f, this->_radius);
            float angle = this->_getRandom(0, 2 * 3.1410f);
            float x = worldPosition.getX() + radius * std::cos(angle);
            float y = worldPosition.getY() + radius * std::sin(angle);
            startPosition.set(x, y, 0);
        }
        if (this->_spaceNode != nullptr)
        {
            // 计算出相对空间节点的位置
            const Mat4 &spaceWorldMatrix = this->_spaceNode->getWorldMatrix();
            Mat4 spaceLocalMatrix;
            Mat4::inverse(spaceWorldMatrix, spaceLocalMatrix);
            Vec3 localPos;
            Mat4::multiplyVec3(spaceLocalMatrix, startPosition, localPos);
            startPosition.set(localPos);
        }
        return startPosition;
    }
    Vec3 UIParticle::_getMoveDirection(Vec3 &startPosition)
    {
        Vec3 moveDirection{0, 0, 0};
        if (this->_emitterMode == EmitterMode::Divergent)
        {
            if (this->_emitterShape == EmitterShape::Point)
            {
                float angle = this->_getRandom(0, 2 * 3.1410f);
                float x = startPosition.getX() + 50 * std::cos(angle);
                float y = startPosition.getY() + 50 * std::sin(angle);
                moveDirection.set(x - startPosition.getX(), y - startPosition.getY(), 0);
            }
            else if (this->_emitterShape == EmitterShape::Circle)
            {
                const Vec3 &worldPosition = this->_node2D->getWorldPosition();
                if (this->_spaceNode != nullptr)
                {
                    const Mat4 &spaceWorldMatrix = this->_spaceNode->getWorldMatrix();
                    Mat4 spaceLocalMatrix;
                    Mat4::inverse(spaceWorldMatrix, spaceLocalMatrix);
                    Vec3 localPos;
                    Mat4::multiplyVec3(spaceLocalMatrix, worldPosition, localPos);
                    moveDirection.set(startPosition.getX() - localPos.getX(), startPosition.getY() - localPos.getY(), startPosition.getZ());    
                }
                else
                {
                    moveDirection.set(startPosition.getX() - worldPosition.getX(), startPosition.getY() - worldPosition.getY(), startPosition.getZ());
                }
            }
        }
        // else if (this->_emitterMode == EmitterMode::Convergent)
        // {
        //     moveDirection.set(worldPosition.getX(), worldPosition.getY(), 0);
        // }
        moveDirection.normalize();
        return moveDirection;
    }

    Color UIParticle::_getStartColor()
    {
        float r = this->_getRandom(this->_startColor[0].getR(), this->_startColor[1].getR());
        float g = this->_getRandom(this->_startColor[0].getG(), this->_startColor[1].getG());
        float b = this->_getRandom(this->_startColor[0].getB(), this->_startColor[1].getB());
        float a = this->_getRandom(this->_startColor[0].getA(), this->_startColor[1].getA());
        return Color(r, g, b, a);
    }
    Color UIParticle::_getEndColor()
    {
        float r = this->_getRandom(this->_endColor[0].getR(), this->_endColor[1].getR());
        float g = this->_getRandom(this->_endColor[0].getG(), this->_endColor[1].getG());
        float b = this->_getRandom(this->_endColor[0].getB(), this->_endColor[1].getB());
        float a = this->_getRandom(this->_endColor[0].getA(), this->_endColor[1].getA());
        return Color(r, g, b, a);
    }

    float UIParticle::_getRandom(float min, float max)
    {
        std::uniform_real_distribution<float> dist(min, max);
        return dist(_rng);
    }

    void UIParticle::Render(Camera *camera)
    {
        if (this->_materialAsset == nullptr||this->_meshAsset == nullptr)
        {
            return;
        }
        for (int i = 0; i < this->_particleNodes.size(); i++)
        {
            ParticleNode &particleNode = this->_particleNodes[i];
            if (!particleNode.isActive)
            {
                continue;
            }
            particleNode.transformMatrix.identity();
            // 角度四元数
            Quat::fromEuler(particleNode.currentAngle.getX(), particleNode.currentAngle.getY(), particleNode.currentAngle.getZ(), this->_globalRotation);
            // 大小
            this->_globalScale.set(particleNode.currentSize.getWidth(), particleNode.currentSize.getHeight(), 1.0f);
            // 粒子节点矩阵
            particleNode.transformMatrix.fromTRS(particleNode.currentPosition, this->_globalRotation, this->_globalScale);
            if (this->_spaceNode != nullptr)
            {
                Mat4::multiply(particleNode.transformMatrix, this->_spaceNode->getWorldMatrix(), particleNode.transformMatrix);
            }
            Mat4::multiply(particleNode.transformMatrix, screen->getDesignFitPhysicalMatrix(), this->_uiViewMatrix);
            this->_materialAsset->setModelWorldMatrix(this->_uiViewMatrix.data());
            this->_materialAsset->setUIColor(particleNode.currentColor.getR(), particleNode.currentColor.getG(), particleNode.currentColor.getB(), particleNode.currentColor.getA());
            BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getRendererCamera(), this->_materialAsset->getGfxMaterial(), this->_meshAsset->getGfxMesh(0));
        }
    }
    void UIParticle::lateRender(Camera *camera)
    {
    }
    void UIParticle::OnDisable()
    {
        UIRenderer::OnDisable();
    }
    void UIParticle::OnDestroy()
    {
        UIRenderer::OnDestroy();
        this->_particleNodes.clear();
        // 材质每个物品都是独立的.直接销毁
        if (this->_materialAsset != nullptr)
        {
            this->_materialAsset->destroy();
        }
        this->_isPlaying = false;
        this->_materialAsset = nullptr;
        // 贴图公用, 不需要销毁
        this->_meshAsset = nullptr;
        // 贴图公用, 不需要销毁
        this->_textureAsset = nullptr;
    }
    UIParticle::~UIParticle()
    {
    }
}