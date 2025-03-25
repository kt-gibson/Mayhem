// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widget/MayhemUserWidget.h"
#include "Animation/WidgetAnimation.h"
#include "Animation/UMGSequencePlayer.h"
#include "MovieScene.h"
#include "MovieSceneSequence.h"
#include "MovieSceneTrack.h"
#include "MovieSceneSection.h"
#include "Tracks/MovieSceneFloatTrack.h"
#include "Sections/MovieSceneFloatSection.h"

//The purpose of this function is to initialize the WidgetController variable and then call the WidgetControllerSet function
void UMayhemUserWidget::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}

void UMayhemUserWidget::SetWidgetCenterScreenPosition()
{
	const FVector2D WidgetCenter = GetDesiredSize() * 0.5f;
	const FVector2D Alignment = FVector2D(0.5f, 0.5f);
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	const FVector2D ViewportCenter = ViewportSize * 0.5f;

	SetAlignmentInViewport(Alignment);
	SetPositionInViewport(ViewportCenter - WidgetCenter);
}

void UMayhemUserWidget::SetAnimationTranslation(UWidgetAnimation* Animation, const FVector2D& NewPosition)
{
	if (!Animation) return;

	UMovieScene* MovieScene = Animation->GetMovieScene();
	MovieScene->GetTracks();

	if (!MovieScene) return;

	for (int32 TrackIdx = 0; TrackIdx < MovieScene->GetTracks().Num(); TrackIdx++)
	{
		UMovieSceneTrack* Track = MovieScene->GetMasterTracks()[TrackIdx];

		UMovieSceneFloatTrack* FloatTrack = Cast<UMovieSceneFloatTrack>(Track);

		if (!FloatTrack) continue;

		for (UMovieSceneSection* Section : FloatTrack->GetAllSections())
		{
			UMovieSceneFloatSection* FloatSection = Cast<UMovieSceneFloatSection>(Section);

			if (!FloatSection) continue;

			FFrameRate FrameRate = FloatSection->GetTypedOuter<UMovieScene>()->GetTickResolution();
			FFrameNumber FrameNumber = (0.5 * FrameRate).RoundToFrame(); //Using 0.5 as the key frame second - can change this to input param

			FMovieSceneFloatValue FloatValue;
			FloatValue.InterpMode = ERichCurveInterpMode::RCIM_Linear;

			if (Track->GetName() == TEXT("Translation.X"))
			{
				FloatValue.Value = NewPosition.X;
				FloatSection->GetChannel().GetData().AddKey(FrameNumber, FloatValue);
			}
			else if (Track->GetName() == TEXT("Translation.X"))
			{
				FloatValue.Value = NewPosition.Y;
				FloatSection->GetChannel().GetData().AddKey(FrameNumber, FloatValue);
			}
		}
	}

	//ModifyAnimationTrack(Animation, NewPosition)
}

void UMayhemUserWidget::ModifyAnimationTrack(UWidgetAnimation* Animation, const FVector2D& NewPosition)
{

}

//The purpose of this function is to retrieve any relevant data from the model
/*void UMayhemUserWidget::WidgetControllerSet()
{

}*/
