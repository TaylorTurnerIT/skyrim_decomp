// Source exposure: mixed (authorized target analysis and anonymous permitted sibling source).
// Code origin: Stamped as a twin of matched 0x89d8a0 (skyrim/ai/combat/CombatPathingGoalPolicyFlank): source copied, names replaced by placeholders; the data the target passes (believed to be a type-name string) stays in the image and is referenced as Owner8c22c0TypeName.
// Origin: adapted from the cited game-code body under anonymous author permission.
// Licence: fo4-private reused with author permission conditional on anonymity.
// Sibling source: fo4-private@1b765c70 src/Game/AI/Combat/CombatBehaviorFlankingMovement.cpp:321
// Function8c22c0: SIBLING(fo4-private@1b765c70, author-permission); body copied from the matched twin at 0x89d8a0, which carries this label; the function and class names are placeholders
// 0x8c22c0 Owner8c22c0::Function8c22c0
// CI hash: 0x8c22c0 ?Function8c22c0@Owner8c22c0@@SAIXZ
#include "Owner8c22c0.h"

// guess: a near twin of matched code; its role here is not established.
unsigned int Owner8c22c0::Function8c22c0()
{
    static unsigned int uiclassType = [] {
        unsigned int aiCRC = 0;
        BSCRC32::GenerateCRC(aiCRC, Owner8c22c0TypeName, 0);
        return aiCRC;
    }();
    return uiclassType;

}
