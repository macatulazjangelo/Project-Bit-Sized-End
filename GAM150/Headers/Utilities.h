#pragma once
static bool isWithinFloatPrecision(float value, float comparedValue, float precisionDrift) {
	if (value > comparedValue)
	{
		if (value - comparedValue <= precisionDrift)
			return true;
	}
	else
	{
		if (comparedValue - value <= precisionDrift)
			return true;
	}
	return false;
}