#pragma once
#include <string>
#include <vector>
#include "core/asset/asset.h"

namespace BooGfx
{
    class GfxMesh;
}
namespace Boo
{
    /**
     * @brief 网格模式
     */
    enum class EMeshMode
    {

        /**
         * @brief ui网格
         */
        UI = 0,
        /**
         * @brief 模型网格
         */
        Model = 1,
    };
    /**
     * @brief 网格模式
     */
    enum class EMeshType
    {
        /**
         * @brief 静态网格
         */
        Static,
        /**
         * @brief 动态网格
         */
        Dynamic,
    };
    struct FMeshPrimitive
    {
        /**
         * @brief 索引
         */
        int index;
        /**
         * @brief 类型
         * 0:ui网格 1:模型网格
         */
        EMeshMode mode;
        /**
         * @brief 顶点位置
         */
        std::vector<float> _positions;
        /**
         * @brief 顶点法线
         */
        std::vector<float> _normals;
        /**
         * @brief 顶点纹理坐标
         */
        std::vector<float> _uvs;
        /**
         * @brief 顶点纹理坐标
         */
        std::vector<float> _uvs1;
        /**
         * @brief 顶点纹理坐标
         */
        std::vector<float> _uvs2;
        /**
         * @brief 顶点颜色
         */
        std::vector<float> _colors;
        /**
         * @brief 顶点切线
         */
        std::vector<float> _tangents;
        /**
         * @brief 顶点索引
         */
        std::vector<uint32_t> _indices;
        /**
         * @brief 顶点骨骼索引
         */
        std::vector<uint32_t> _joints;
        /**
         * @brief 顶点权重
         */
        std::vector<float> _weights;
    };
    
}
namespace Boo
{
    
    class AssetManager;
    /**
     * @brief 网格资产
     */
    class MeshAsset : public Asset
    {
    private:
        EMeshType _meshType;
        /**
         * @brief 网格原语
         * 创建了gfx网格后，原顶点数据不会保留
         */
        std::vector<FMeshPrimitive> _primitives;
        std::vector<BooGfx::GfxMesh *> _gfxMeshes;
        void _createMesh(EMeshType meshType, std::vector<FMeshPrimitive> &primitives);
        void _prepareVertexData(FMeshPrimitive &primitive,std::vector<float> &vertexData);
    public:
        MeshAsset(AssetManager *manager);
        MeshAsset(AssetManager *manager, std::string path, std::string name);
        /**
         * @brief 创建网格
         *
         * @param primitives 网格原语
         */
        void create(std::vector<FMeshPrimitive> primitives);
        /**
         * @brief 创建动态网格
         *
         * @param primitives 网格原语
         */
        void createDynamic(std::vector<FMeshPrimitive> primitives);
        /**
         * @brief 更新动态网格
         *
         * @param index 索引
         * @param data 网格原语
         */
        void updateDynamicSubMesh(int index, FMeshPrimitive &data);
        const size_t getSubMeshCount();
        BooGfx::GfxMesh *getGfxMesh(int index);
        void destroy();
        ~MeshAsset();
    };

} // namespace Boo
