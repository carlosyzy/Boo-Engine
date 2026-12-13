#include "alpha.h"
#include "boo.h"
#include "log.h"
#include "core/event/event.h"
#include "core/scene/node-2d.h"
#include "core/scene/node-3d.h"
#include "core/screen/screen.h"
#include "core/renderer/camera.h"
#include "core/renderer/ui/ui-sprite.h"
#include "core/renderer/ui/ui-bmfont-text.h"
#include "core/asset/asset-manager.h"
#include "core/asset/bmfont-asset.h"
#include "core/gfx/gfx-manager.h"
namespace Boo
{

  Alpha::Alpha(const std::string name, const std::string uuid)
      : Scene(name, uuid),
        _width(0),
        _height(0),
        _uiCamera(nullptr),
        _ndAlpha(nullptr),
        _spriteAlpha(nullptr),
        _ndSplash(nullptr),
        _spriteSplash(nullptr),
        _launchDt(0),
        _launchDuration(1)
  {
  }

  void Alpha::init(float alphaTime)
  {
    LOGI("[Boo:Alpha]::Initialize alpha scene");
    this->_launchDuration = alphaTime;
    this->_initCamera();
    this->_initAlpha();
    this->_isInited = true;
  }
  void Alpha::_initCamera()
  {
    Node2D *node2d = this->getRoot2D();
    Node2D *ndCamera = new Node2D("UI-Camera");
    node2d->addChild(ndCamera);
    ndCamera->setPosition(0.0f, 0.0f, 100.0f);
    this->_uiCamera = dynamic_cast<Camera *>(ndCamera->addComponent("Camera"));
    this->_uiCamera->addGroupID(ENodeGroup::Node2D);
    this->_uiCamera->setProjection(ECameraProjection::Ortho);
  }
  void Alpha::_initAlpha()
  {
    this->_initAlphaBg();
    this->_initAlphaSplash();
  }
  void Alpha::_initAlphaBg()
  {
    Node2D *node2d = this->getRoot2D();
    this->_ndAlpha = new Node2D("Alpha");
    this->_ndAlpha->setSize(screen->getDesignWidth(), screen->getDesignHeight());
    this->_ndAlpha->setPosition(0.0f, 0.0f, 0.0f);
    node2d->addChild(this->_ndAlpha);
    // 添加alpha
    this->_spriteAlpha = dynamic_cast<UISprite *>(this->_ndAlpha->addComponent("UISprite"));
    if (this->_spriteAlpha != nullptr)
    {
      this->_spriteAlpha->setMaterial(AssetBuiltinMaterial::UI);
      this->_spriteAlpha->setTexture(AssetBuiltinTexture::Default);
      this->_spriteAlpha->setColor(0.0f, 0.0f, 0.0f, 1.0f);
    }
  }
  void Alpha::_initAlphaSplash()
  {
    Node2D *node2d = this->getRoot2D();
    // 添加logo splash
    this->_ndSplash = new Node2D("Splash");
    node2d->addChild(this->_ndSplash);
    // this->_ndSplash->setAngle(80.0f);
    this->_ndSplash->setPosition(0.0f, 50.0f, 0.0f);
    this->_ndSplash->setSize(85.0f, 85.0f);
    Component *compSplash = this->_ndSplash->addComponent("UISprite");
    if (compSplash != nullptr)
    {
      this->_spriteSplash = dynamic_cast<UISprite *>(compSplash);
      this->_spriteSplash->setMaterial(AssetBuiltinMaterial::UI);
      this->_spriteSplash->setColor(1.0f, 1.0f, 1.0f, 1.0f);
      this->_spriteSplash->setTexture(AssetBuiltinTexture::Splash);
    }

    // //创建一个子节点
    // Node2D *ndSplashChild = new Node2D("Splash-Child");
    // this->_ndSplash->addChild(ndSplashChild);
    // ndSplashChild->setPosition(100.0f, 0.0f, 0.0f);
    // ndSplashChild->setSize(85.0f, 85.0f);
    // UISprite *compSplashChild = dynamic_cast<UISprite *>(ndSplashChild->addComponent("UISprite"));
    // compSplashChild->setMaterial(AssetBuiltinMaterial::UI);
    // compSplashChild->setTexture(AssetBuiltinTexture::Default);
    // compSplashChild->setColor(1.0f, 1.0f, 1.0f, 1.0f);
  }
  void Alpha::update(float &dt)
  {
    Scene::update(dt);
    if (!this->_isInited)
    {
      return;
    }
    if (this->_launchDuration > 0 && this->_launchDt > this->_launchDuration)
    {
      this->_launchDuration = -1;
      event->emit(EventEngine_Launch);
    }
    this->_launchDt += dt;
  }
  void Alpha::destroy()
  {
    Scene::destroy();
  }
  Alpha::~Alpha() {}

} // namespace Boo
