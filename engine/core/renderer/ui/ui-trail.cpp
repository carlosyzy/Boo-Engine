#include "core/renderer/ui/ui-trail.h"
#include "boo.h"
#include "log.h"
#include "core/scene/node-2d.h"
#include "core/renderer/ui/ui-sprite.h"
#include "core/renderer/camera.h"
#include "core/asset/texture-asset.h"

#include "core/asset/material-asset.h"
#include "core/gfx/gfx-manager.h"
#include "core/asset/atlas-asset.h"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace Boo
{
    namespace
    {
        constexpr float kPointEpsilon = 1e-4f;
    }

    UITrail::UITrail(std::string name, Node *node, std::string uuid)
        : UIRenderer(name, node, uuid),
          _materialAsset(nullptr),
          _textureAsset(nullptr),
          _atlasAsset(nullptr),
          _atlasFrame{},
          _primitive{},
          _meshAsset(nullptr),
          _density(10),
          _width(10),
          _lifeTime(1.0f),
          _isPlaying(false),
          _geometryDirty(true),
          _asyncTextureId(-1)
    {
        this->_layer = EComponentLayer::Layer2D;
        this->_createDefaultMaterial();
        this->_createDefaultMesh();
        this->_resetAtlasFrame();
    }

    void UITrail::_createDefaultMaterial()
    {
        MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(AssetBuiltinMaterial::UITrail));
        this->_materialAsset = assetManager->cloneMaterial(mtl);
        this->_materialAsset->setTexture(AssetBuiltinTexture::Default);
    }

    void UITrail::_createDefaultMesh()
    {
        if (_density < 2)
        {
            return;
        }
        this->_meshAsset = assetManager->newMesh();
        this->_primitive = {};
        this->_primitive.index = 0;
        this->_primitive.mode = EMeshMode::UI;

        const int segments = _density - 1;
        const size_t vertices = static_cast<size_t>(segments) * 6;
        this->_primitive._positions.resize(vertices * 3);
        this->_primitive._uvs.resize(vertices * 2);
        this->_primitive._indices.resize(vertices);
        std::iota(this->_primitive._indices.begin(), this->_primitive._indices.end(), uint32_t{0});

        for (int i = 0; i < segments; ++i)
        {
            const float x = i * 10.0f;
            const float h = (std::max)(0, _width) * 0.5f;

            // 左为头，右为尾。每段两个三角形，索引直接对应顶点号。
            const float positions[] = {
                x, h, 0,
                x, -h, 0,
                x + 10, -h, 0,
                x, h, 0,
                x + 10, -h, 0,
                x + 10, h, 0};
            const float u0 = static_cast<float>(i) / segments;
            const float u1 = static_cast<float>(i + 1) / segments;
            const float uvs[] = {
                u0, 0,
                u0, 1,
                u1, 1,
                u0, 0,
                u1, 1,
                u1, 0};

            std::copy(positions, positions + 18, _primitive._positions.begin() + i * 18);
            std::copy(uvs, uvs + 12, _primitive._uvs.begin() + i * 12);
        }
        std::vector<FMeshPrimitive> primitives = {this->_primitive};
        this->_meshAsset->createDynamic(primitives);
        this->_trailPaths.reserve(_density);
        this->_offsets.reserve(_density);
    }

    void UITrail::OnAwake()
    {
        UIRenderer::OnAwake();
    }

    void UITrail::OnEnable()
    {
        UIRenderer::OnEnable();
    }
    void UITrail::play()
    {
        _isPlaying = true;
    }

    void UITrail::stop()
    {
        _isPlaying = false;
        _points.clear();
        _trailPaths.clear();
        _geometryDirty = true;
    }

    void UITrail::setWidth(int width)
    {
        this->_width = (std::max)(0, width);
    }

    void UITrail::setLifeTime(float lifeTime)
    {
        this->_lifeTime = (std::max)(0.0f, lifeTime);
    }
    void UITrail::setColor(Color &color)
    {
        if (color.getR() == this->_color.getR() &&
            color.getG() == this->_color.getG() &&
            color.getB() == this->_color.getB() &&
            color.getA() == this->_color.getA())
        {
            return;
        }
        this->setColor(color.getR(), color.getG(), color.getB(), color.getA());
    }
    void UITrail::setColor(std::string color)
    {
        if (color == this->_color.hexString())
        {
            return;
        }
        Color c(color);
        this->setColor(c.getR(), c.getG(), c.getB(), c.getA());
    }
    void UITrail::setColor(float r, float g, float b, float a)
    {
        if (r == this->_color.getR() &&
            g == this->_color.getG() &&
            b == this->_color.getB() &&
            a == this->_color.getA())
        {
            return;
        }
        this->_color.set(r, g, b, a);
        if (this->_materialAsset != nullptr)
        {
            this->_materialAsset->setUIColor(this->_color.getR(), this->_color.getG(), this->_color.getB(), this->_color.getA());
        }
    }

    void UITrail::setMaterial(std::string material)
    {
        MaterialAsset *mtl = dynamic_cast<MaterialAsset *>(assetManager->getAsset(material, true));
        if (mtl == nullptr)
        {
            LOGE("[Boo:UITrail]::Material not found (path: %s)", material.c_str());
            return;
        }
        this->setMaterial(mtl);
    }
    void UITrail::setMaterial(MaterialAsset *material)
    {
        if (material == nullptr)
        {
            LOGE("[Boo:UITrail]::Cannot set material: material pointer is null");
            return;
        }
        this->_materialAsset->sync(material);
        this->_materialAsset->setUIColor(this->_color.getR(), this->_color.getG(), this->_color.getB(), this->_color.getA());
        this->_materialAsset->setTexture(this->_textureAsset);
        this->_materialAsset->setUIAtlasFrame(this->_atlasFrame.sourceUVX, this->_atlasFrame.sourceUVY, this->_atlasFrame.sourceUVWidth, this->_atlasFrame.sourceUVHeight, this->_atlasFrame.colorUVX, this->_atlasFrame.colorUVY, this->_atlasFrame.colorUVWidth, this->_atlasFrame.colorUVHeight);
    }

    void UITrail::setTexture(std::string path)
    {
        TextureAsset *texture = dynamic_cast<TextureAsset *>(assetManager->getAsset(path, true));
        this->setTexture(texture);
    }
    void UITrail::setTexture(TextureAsset *texture)
    {
        this->_cleanAsyncLoadCall();
        this->_resetAtlasFrame();
        // 从图集切回散图时恢复完整纹理UV，避免沿用上一帧的裁剪区域。
        this->_atlasAsset = nullptr;
        this->_textureAsset = texture;
        if (this->_materialAsset == nullptr)
        {
            return;
        }
        this->_materialAsset->setTexture(this->_textureAsset);
        this->_materialAsset->setUIAtlasFrame(this->_atlasFrame.sourceUVX, this->_atlasFrame.sourceUVY, this->_atlasFrame.sourceUVWidth, this->_atlasFrame.sourceUVHeight, this->_atlasFrame.colorUVX, this->_atlasFrame.colorUVY, this->_atlasFrame.colorUVWidth, this->_atlasFrame.colorUVHeight);
    }
    void UITrail::setTextureAsync(std::string path)
    {
        this->_cleanAsyncLoadCall();
        this->_asyncTextureId = assetManager->asyncLoadAsset(path, [this](Asset *asset)
                                                             { 
				this->setTexture(dynamic_cast<TextureAsset *>(asset)); });
    }
    void UITrail::setAtlasFrame(std::string path, std::string frameName)
    {
        this->_cleanAsyncLoadCall();
        if (path.empty() || frameName.empty())
        {
            LOGE("[Boo:UITrail]::Cannot set atlas frame: path or frame name is empty");
            return;
        }   
        AtlasAsset *atlas = dynamic_cast<AtlasAsset *>(assetManager->getAsset(path, true));
        this->setAtlasFrame(atlas, frameName);
    }
    void UITrail::setAtlasFrame(AtlasAsset *atlas, std::string frameName)
    {
        this->_cleanAsyncLoadCall();
        if (atlas == nullptr || frameName.empty())
        {
            LOGE("[Boo:UITrail]::Cannot set atlas frame: atlas or frame name is null");
            return;
        }
        this->_atlasAsset = atlas;
        this->_textureAsset = atlas->getTextureAsset();
        this->_updateAtlasFrameData(frameName);
        if (this->_materialAsset == nullptr)
        {
            return;
        }
        this->_materialAsset->setTexture(this->_textureAsset);
        this->_materialAsset->setUIAtlasFrame(this->_atlasFrame.sourceUVX, this->_atlasFrame.sourceUVY, this->_atlasFrame.sourceUVWidth, this->_atlasFrame.sourceUVHeight, this->_atlasFrame.colorUVX, this->_atlasFrame.colorUVY, this->_atlasFrame.colorUVWidth, this->_atlasFrame.colorUVHeight);
    }
    void UITrail::setAtlasFrameAsync(std::string path, std::string frameName)
    {
        this->_cleanAsyncLoadCall();
        if (path.empty() || frameName.empty())
            return;
        this->_asyncTextureId = assetManager->asyncLoadAsset(path, [this, frameName](Asset *asset)
                                                             { this->setAtlasFrame(dynamic_cast<AtlasAsset *>(asset), frameName); });
    }
    void UITrail::_updateAtlasFrameData(std::string frameName)
    {
        if (this->_atlasAsset == nullptr)
        {
            return;
        }
        const AtlasFrameData &atlasFrameData = this->_atlasAsset->getAtlasFrame(frameName);
        this->_atlasFrame.sourceWidth = atlasFrameData.sourceWidth;
        this->_atlasFrame.sourceHeight = atlasFrameData.sourceHeight;
        this->_atlasFrame.sourceUVX = atlasFrameData.sourceUVX;
        this->_atlasFrame.sourceUVY = atlasFrameData.sourceUVY;
        this->_atlasFrame.sourceUVWidth = atlasFrameData.sourceUVWidth;
        this->_atlasFrame.sourceUVHeight = atlasFrameData.sourceUVHeight;
        this->_atlasFrame.colorUVX = atlasFrameData.colorUVX;
        this->_atlasFrame.colorUVY = atlasFrameData.colorUVY;
        this->_atlasFrame.colorUVWidth = atlasFrameData.colorUVWidth;
        this->_atlasFrame.colorUVHeight = atlasFrameData.colorUVHeight;
        this->_atlasFrame.rotated = atlasFrameData.isRotated ? 1.0f : 0.0f;
    }
    void UITrail::_resetAtlasFrame()
    {
        this->_atlasFrame.sourceWidth = 0.0f;
        this->_atlasFrame.sourceHeight = 0.0f;
        this->_atlasFrame.sourceUVX = 0.0f;
        this->_atlasFrame.sourceUVY = 0.0f;
        this->_atlasFrame.sourceUVWidth = 1.0f;
        this->_atlasFrame.sourceUVHeight = 1.0f;
        this->_atlasFrame.colorUVX = 0.0f;
        this->_atlasFrame.colorUVY = 0.0f;
        this->_atlasFrame.colorUVWidth = 1.0f;
        this->_atlasFrame.colorUVHeight = 1.0f;
        this->_atlasFrame.rotated = false ? 0.0f : 1.0f;
    }
    void UITrail::_cleanAsyncLoadCall()
    {
        assetManager->removeAsyncLoadCall(this->_asyncTextureId);
        this->_asyncTextureId = -1;
    }

    void UITrail::Update(float dt)
    {
        UIRenderer::Update(dt);
    }
    void UITrail::LateUpdate(float dt)
    {
        UIRenderer::LateUpdate(dt);
        _updatePoint(dt);
        if (!_geometryDirty)
        {
            return;
        }

        _updateTrailPath();
        _updateTrailMesh();
        _geometryDirty = false;
    }

    void UITrail::_updatePoint(float dt)
    {
        dt = std::isfinite(dt) ? (std::max)(0.0f, dt) : 0.0f;
        for (auto &p : _points)
        {
            p.time += dt;
        }

        // deque队尾为最旧点，移除不再触发vector逐点erase搬移。
        while (!_points.empty() && _points.back().time >= _lifeTime)
        {
            _points.pop_back();
            _geometryDirty = true;
        }

        if (!_isPlaying || !_node2D || _lifeTime <= 0)
        {
            return;
        }

        const auto &pos = _node2D->getWorldPosition();
        const float x = pos.getX();
        const float y = pos.getY();
        if (!std::isfinite(x) || !std::isfinite(y))
        {
            return;
        }

        if (!_points.empty())
        {
            const float dx = x - _points.front().x;
            const float dy = y - _points.front().y;
            if (dx * dx + dy * dy < kPointEpsilon * kPointEpsilon)
            {
                // 静止时保留头，不堆积重复点。
                _points.front().time = 0;
                return;
            }
        }

        // 逐帧记录，小于2px的慢速运动也能形成拖尾。
        _points.push_front({0, x, y});
        _geometryDirty = true;
    }

    void UITrail::_updateTrailPath()
    {
        _trailPaths.clear();
        if (_density < 2 || _points.size() < 2)
        {
            return;
        }

        _arcLengths.resize(_points.size());
        _arcLengths[0] = 0;
        for (size_t i = 1; i < _points.size(); ++i)
        {
            _arcLengths[i] = _arcLengths[i - 1] + std::hypot(
                                                      _points[i].x - _points[i - 1].x,
                                                      _points[i].y - _points[i - 1].y);
        }

        const float total = _arcLengths.back();
        if (total <= kPointEpsilon)
        {
            return;
        }

        size_t j = 0;
        for (int i = 0; i < this->_density; ++i)
        {
            const float target = total * (static_cast<float>(i) / (this->_density - 1));
            while (j + 1 < this->_points.size() - 1 && _arcLengths[j + 1] < target)
            {
                ++j;
            }

            const float length = _arcLengths[j + 1] - _arcLengths[j];
            const float t = length > kPointEpsilon ? std::clamp((target - _arcLengths[j]) / length, 0.0f, 1.0f) : 0;
            const auto &a = _points[j];
            const auto &b = _points[j + 1];
            _trailPaths.emplace_back(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, 0);
        }

        _trailPaths.front().set(_points.front().x, _points.front().y, 0);
        _trailPaths.back().set(_points.back().x, _points.back().y, 0);
    }

    void UITrail::_updateTrailMesh()
    {
        if (!_meshAsset || _trailPaths.size() < 2)
        {
            return;
        }

        const size_t count = _trailPaths.size();
        if (_primitive._positions.size() != (count - 1) * 18)
        {
            return;
        }

        _offsets.resize(count);
        const float half = (std::max)(0, this->_width) * 0.5f;
        for (size_t i = 0; i < count; ++i)
        {
            // 取相邻非重合点的方向，重复点/急转弯不能归一化零向量。
            float ax = 0;
            float ay = 0;
            float bx = 0;
            float by = 0;
            bool incoming = false;
            bool outgoing = false;

            for (size_t j = i; j > 0; --j)
            {
                ax = _trailPaths[i].getX() - _trailPaths[j - 1].getX();
                ay = _trailPaths[i].getY() - _trailPaths[j - 1].getY();
                const float len = std::hypot(ax, ay);
                if (len > kPointEpsilon)
                {
                    ax /= len;
                    ay /= len;
                    incoming = true;
                    break;
                }
            }

            for (size_t j = i + 1; j < count; ++j)
            {
                bx = _trailPaths[j].getX() - _trailPaths[i].getX();
                by = _trailPaths[j].getY() - _trailPaths[i].getY();
                const float len = std::hypot(bx, by);
                if (len > kPointEpsilon)
                {
                    bx /= len;
                    by /= len;
                    outgoing = true;
                    break;
                }
            }

            if (!incoming && !outgoing)
            {
                _offsets[i].set(0, 0, 0);
                continue;
            }
            if (!incoming)
            {
                ax = bx;
                ay = by;
            }
            if (!outgoing)
            {
                bx = ax;
                by = ay;
            }

            float nx = -ay - by;
            float ny = ax + bx;
            float extent = half;
            const float len = std::hypot(nx, ny);
            if (len <= kPointEpsilon)
            {
                nx = -by;
                ny = bx;
            }
            else
            {
                nx /= len;
                ny /= len;
                const float cosine = nx * (-by) + ny * bx;
                // 斜接保持转角宽度，最大两倍半宽，限制锐角尖刺。
                extent = cosine > kPointEpsilon ? (std::min)(half / cosine, half * 2) : half;
            }
            _offsets[i].set(nx * extent, ny * extent, 0);
        }

        const auto &mat = screen->getDesignFitPhysicalMatrix();
        float scaleX = mat.getM0();
        float scaleY = mat.getM5();
        float phyWidth = static_cast<float>(screen->getPhysicalWidth());
        float phyHeight = static_cast<float>(screen->getPhysicalHeight());

        for (size_t i = 0; i + 1 < count; ++i)
        {
            const auto write = [&](size_t vertex, size_t section, float side)
            {
                const auto &p = _trailPaths[section];
                const auto &n = _offsets[section];
                const size_t offset = i * 18 + vertex * 3;
                _primitive._positions[offset] = (p.getX() + n.getX() * side) * scaleX;
                _primitive._positions[offset + 1] = (p.getY() + n.getY() * side) * scaleY;
                _primitive._positions[offset + 2] = 0;
            };

            // 头上/头下/尾下，头上/尾下/尾上。相邻段复用同一截面，不留接缝。
            write(0, i, 1);
            write(1, i, -1);
            write(2, i + 1, -1);
            write(3, i, 1);
            write(4, i + 1, -1);
            write(5, i + 1, 1);
        }

        _meshAsset->updateDynamicSubMesh(0, _primitive); // UV和索引只创建一次
    }

    void UITrail::Render(Camera *camera)
    {
        if (this->_width <= 0 || _trailPaths.size() < 2)
        {
            return; // 宽度或轨迹点数量不足
        }
        if (this->_materialAsset == nullptr || this->_meshAsset == nullptr)
        {
            return;
        }
        UIRenderer::Render(camera);
        BooGfx::GfxManager::getInstance()->submitRendererCameraObject(camera->getRendererCamera(), this->_materialAsset->getGfxMaterial(), this->_meshAsset->getGfxMesh(0));
        // 增加渲染物体数量
        // profiler->addObjectCount(1);
    }

    void UITrail::OnDisable()
    {
        UIRenderer::OnDisable();
        this->stop();
    }

    void UITrail::OnDestroy()
    {
        UIRenderer::OnDestroy();
        this->stop();
        // 调试节点挂在当前节点下，由节点树统一销毁。
        if (this->_meshAsset)
        {
            this->_meshAsset->destroy();
            delete this->_meshAsset;
            this->_meshAsset = nullptr;
        }
        if (this->_materialAsset)
        {
            this->_materialAsset->destroy();
            delete this->_materialAsset;
            this->_materialAsset = nullptr;
        }
        this->_textureAsset = nullptr;
    }

    UITrail::~UITrail()
    {
    }
}
