#include <didpix/apps/inspector/ports.hpp>

namespace didpix::apps::inspector {

Interface ports(const model::Signature &signature, const model::Symbols &assumptions,
                std::stop_token stop) {
    return model::describe(signature, assumptions, stop);
}

} // namespace didpix::apps::inspector
