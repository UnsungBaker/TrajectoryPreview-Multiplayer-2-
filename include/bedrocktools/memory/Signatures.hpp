#pragma once

#include <bedrocktools/Export.hpp>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace bedrocktools::memory {

enum class SignatureId : std::uint16_t {
    NormalTick,
    LevelDtor,
    ServerPlayerNormalTick,
    ServerPlayerDtor,
    ContainerScreenControllerOpen,
    ContainerScreenControllerDtor,
    ChatScreenOpen,
    ChatScreenDtor,
    RenderLevel,
    TessellatorBegin,
    TessellatorColor,
    TessellatorVertex,
    MeshHelpersRenderMeshImmediately,
    MeshHelpersRenderMeshImmediately2,
    RenderMaterialGroupCommon,
    ActorFetchNearbyActorsSorted,
    ActorIsPlayer,
    ActorIsInvisible,
    ActorGetOffhandSlot,
    BlockSourceIsSolidBlockingBlock,
    ItemStackBaseGetRawNameId,
    NbtTreeFind,
    Count
};

inline constexpr std::size_t SignatureCount = static_cast<std::size_t>(SignatureId::Count);

struct SignatureDefinition {
    SignatureId id;
    std::string_view pattern;
    std::string_view rtti{};
    std::size_t vtableSlot = 0;
};

BEDROCKTOOLS_API bool resolveAll(std::string_view libraryName = "libminecraftpe.so");
BEDROCKTOOLS_API std::uintptr_t resolve(SignatureId id);
BEDROCKTOOLS_API void clear();

}
