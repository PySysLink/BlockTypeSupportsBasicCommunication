#include <PySysLinkBase/IBlockFactory.h>
#include "BlockFactoryCommunication.h"
#include <PySysLinkBase/Logging.h>

extern "C" void RegisterBlockFactories(std::map<std::string, std::shared_ptr<PySysLinkBase::IBlockFactory>>& registry, std::map<std::string, PySysLinkBase::ConfigurationValue> pluginConfiguration) {
    registry["BasicCommunication"] = std::make_shared<BlockTypeSupports::BasicCommunicationSupport::BlockFactoryCommunication>(pluginConfiguration);
}

PSL_DEFINE_PLUGIN_LOGGER("plugin/communication");
