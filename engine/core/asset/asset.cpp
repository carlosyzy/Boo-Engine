#include "asset.h"
#include "boo.h"
#include "core/util/uuid-util.h"
namespace Boo
{

    Asset::Asset(AssetManager *manager) : _manager(manager),
                                          _type(EAssetType::None),
                                          _uuid(UuidUtil::generateUUID()),
                                          _name(""),
                                          _path("")
    {
    }
    Asset::Asset(AssetManager *manager, std::string path, std::string name) : _manager(manager),
                                                                              _type(EAssetType::None),
                                                                              _uuid(path),
                                                                              _name(name),
                                                                              _path(path)
    {
    }
    const std::string &Asset::getUuid()
    {
        return this->_uuid;
    }
    const std::string &Asset::getName()
    {
        return this->_name;
    }
    void Asset::setName(std::string name)
    {
        this->_name = name;
    }
    const std::string &Asset::getPath()
    {
        return this->_path;
    }
    void Asset::setIsPerpetual(bool &isPerpetual)
    {
        this->_isPerpetual = isPerpetual;
    }
    const bool &Asset::getIsPerpetual()
    {
        return this->_isPerpetual;
    }

    void Asset::destroy()
    {
    }
    Asset::~Asset()
    {
    }

} // namespace Boo
