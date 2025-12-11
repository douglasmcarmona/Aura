#pragma once

#define CAPTURE_ATTRIBUTE_MAGNITUDE(Attribute, CaptureDef, SourceTarget, EvaluationParams, ExecutionParams) \
	float SourceTarget##Attribute = 0.f; \
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(CaptureDef, EvaluationParams, SourceTarget##Attribute); \
	SourceTarget##Attribute = FMath::Max<float>(SourceTarget##Attribute, 0.f); \

#define CREATE_EVALUATION_PARAMETERS(Spec) \
	FAggregatorEvaluateParameters EvaluationParams; \
	EvaluationParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags(); \
	EvaluationParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
