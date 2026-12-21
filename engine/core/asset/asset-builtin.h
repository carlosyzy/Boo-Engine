#pragma once
namespace Boo
{
    class AssetManager;
    class AssetBuiltin
    {
    private:
        AssetManager *_manager = nullptr;
    private:  
        void _initDefaultTexture();
        // ui-mesh
        void _initDefaultMeshUI();
        void _initDefaultMesh3D();
        // ui材质-shader
        void _initDefaultUIShader();
        void _initDefaultUIMaterial();
        // ui-mask材质-shader
        void _initDefaultUIMaskShader();
        void _initDefaultUIMaskMaterial();
        // ui-trail材质-shader
        void _initDefaultUITrailShader();
        void _initDefaultUITrailMaterial();

        void _initDefaultBmFont();

        void _initDefaultUnlitShader();
        void _initDefaultUnlitMaterial();

    public:
        AssetBuiltin(AssetManager *manager);
        ~AssetBuiltin();
    };

} // namespace Boo
