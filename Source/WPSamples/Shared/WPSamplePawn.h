// Copyright (c) 2026 Wealk's Playground. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "WPSamplePawn.generated.h"

class UInputAction;
class UInputMappingContext;

/** Base of what the player moves in the samples. It adds the mapping context and reads the move action. */
UCLASS(Abstract)
class AWPSamplePawn : public APawn
{
	GENERATED_BODY()

public:
	AWPSamplePawn();

protected:
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Current value of the move action: X is right and Y is forward. */
	FVector2D GetMoveInput() const;

	/** Keys of the samples. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	TObjectPtr<UInputMappingContext> MappingContext;

	/** Two-dimensional move action. */
	UPROPERTY(EditDefaultsOnly, Category = "WP|Samples")
	TObjectPtr<UInputAction> MoveAction;
};
