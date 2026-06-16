#include "Pedestrian.h"
#include "TestActorDataAsset.h"
#include "PaperZDAnimationComponent.h"
#include "PaperZDAnimInstance.h"
#include "PaperFlipbookComponent.h" 

APedestrian::APedestrian()
{
    // DOCUMENTATION RULE: Do NOT use CreateDefaultSubobject for 'Sprite' here.
    // APaperCharacter already created it. Overwriting it causes the access error.
    MoveSpeed = 200.0f;
}

void APedestrian::InitializeFromData(UTestActorDataAsset* DataAsset)
{
    if (!DataAsset) return;

    // 1. Standard Property Setup
    MoveSpeed = DataAsset->BaseSpeed * DataAsset->SpeedMultiplier;

    // 2. Access the Sprite via the Public Getter (Documentation Method)
    UPaperFlipbookComponent* MyFlipbook = GetSprite();
    
    if (MyFlipbook)
    {
        // Apply your visuals from the DataAsset
        MyFlipbook->SetSpriteColor(DataAsset->SpriteTint);
    }
    
    // 3. Solve the "No Animation Class" Error
    // We find the PaperZD component you added in the Blueprint
    UPaperZDAnimationComponent* AnimComp = FindComponentByClass<UPaperZDAnimationComponent>();
    
    if (AnimComp && MyFlipbook)
    {
        // OFFICIAL HANDSHAKE: Manually link the animation brain to the visual body
        AnimComp->InitRenderComponent(MyFlipbook);

        // 4. Play the Walk Animation from the DataAsset
        if (DataAsset->WalkAnimation)
        {
            UPaperZDAnimInstance* AnimInst = AnimComp->GetAnimInstance();
            if (AnimInst)
            {
                AnimInst->PlayAnimationOverride(DataAsset->WalkAnimation);
            }
        }
    }
}