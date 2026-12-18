#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include "core/util/json-util.h"
#include "core/asset/asset.h"
namespace Boo
{
	class AssetManager;
	class JsonAsset : public Asset
	{
	private:
		std::string _originalData = "";
        json _json;
	protected:
	public:
		JsonAsset(AssetManager *manager);
		JsonAsset(AssetManager *manager, std::string path, std::string name);
		void create(const std::string &originalData);
        const json& getJson();
		void destroy() override;
		~JsonAsset() {}
	};

} // namespace Boo