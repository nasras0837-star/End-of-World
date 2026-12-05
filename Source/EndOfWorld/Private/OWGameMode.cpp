#include "OWGameMode.h"
#include "OWPlayerCharacter.h"

AOWGameMode::AOWGameMode()
{
    DefaultPawnClass = AOWPlayerCharacter::StaticClass();
}