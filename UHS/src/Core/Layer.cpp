#include "uhepch.h"
#include "Core/Layer.h"
namespace UHE {

    Layer::Layer(const std::string& debugName)
        : m_DebugName(debugName)
    {
    }

    Layer::~Layer() {}

}
