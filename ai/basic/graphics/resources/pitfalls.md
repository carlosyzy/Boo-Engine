# Graphics 踩坑记录

## 格式

- 材质 `.mtl` 是 JSON，不能使用 Wavefront MTL 文本格式。
- 加载器要求 `layer` / `type` / `vert` / `frag` 四个字段；`layer` 为 UI=0 或 Model=1，`type` 为 Opaque=0 或 Transparent=1。[GLBModel](../../components/resources/glb-model.md) 默认使用 Model 层的 Unlit 材质，自定义材质需匹配 `mainTexture` 纹理槽。
- `vert` / `frag` 引用离线编译后的 `.spv`；运行时 GLSL 创建函数当前返回空。

## 属性与纹理绑定

- 纹理槽顺序和属性排列需匹配实际 shader 与 GfxMaterial 的描述符/数据布局，不能只凭属性名推断绑定。
- 优先以已有内置材质（`engine/core/asset/builtin/asset-builtin-material-ui.h`）为模板。

## 共享与克隆

- 缓存材质可能被多个对象共享；需要独立修改时，先检查渲染组件是否已克隆（UISprite 构造时已克隆默认 UI 材质），再决定是否调用 `AssetManager::cloneMaterial`。
- 避免重复克隆或销毁共享资源。

## 底层渲染

- 改引擎渲染流程时继续查看 `core/gfx/renderer` 与 `core/gfx/base`；业务 UI 优先使用 [Renderer](../../renderer/SKILL.md) 的渲染组件。

## 编译与加载

- 引擎只加载预编译的 `.spv`，运行时 GLSL 创建函数当前返回空；`.vert` / `.frag` 虽被识别为资源扩展名，但直接加载得到的是空资源。
- `.vert` 用 `-S vert` 编译，`.frag` 用 `-S frag` 编译，阶段写错会得到无法使用的产物。
- SPIR-V 按 32 位字组织，`ShaderAsset::create` 接收的是 `std::vector<uint32_t>`，不是文本或字节字符串。

## Push Constant

- 属性只推送到片元着色器阶段，顶点着色器里读取不到。
- 接收块成员按声明顺序与材质属性对应，与名字无关；增删属性或调换顺序后，着色器必须同步修改。
- 引擎按属性顺序紧密排列、不做对齐填充；vec2、vec3、vec4 属性在接收块中要拆成对应数量的 `float`。
- 内置着色器不含 push constant，使用属性需要自己编写片元着色器并配置材质。
- Vulkan 只保证至少 128 字节可用，单个材质的属性总大小建议不超过这个值。
- 材质未声明属性时，引擎不推送 push constant。

## 顶点输入与纹理

- 顶点输入的 location 编号固定，自定义顶点着色器须沿用同一布局。
- 片元着色器的纹理采样器使用 `set = 0`，binding 1 ~ 10 对应材质的 10 个纹理槽。
- 自定义片元着色器若不处理 `atlasSourceRect` / `atlasColorRect`，该材质就没有图集子图裁剪效果，使用图集帧时需自行采样。

## 属性修改

- `setProperty` 只能修改 `.mtl` 中已声明的属性，名称或值类型与声明不一致时不会生效。
