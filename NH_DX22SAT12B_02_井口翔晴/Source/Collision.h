#pragma once
#include <DirectXMath.h>

namespace Collision
{
	/// <summary>
	/// XZ•½–Êã‚Å‚Ìü•ª‚Æ‰~‚ÌÕ“Ë”»’è
	/// </summary>
	bool SegmentCircleXZ(
		const DirectX::XMFLOAT3& segStart,
		const DirectX::XMFLOAT3& segEnd,
		const DirectX::XMFLOAT3& circleCenter,
		float circleRadius);
}