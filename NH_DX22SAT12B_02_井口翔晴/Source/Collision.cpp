#include "Collision.h"
#include <algorithm>

bool Collision::SegmentCircleXZ(const DirectX::XMFLOAT3& segStart, const DirectX::XMFLOAT3& segEnd, const DirectX::XMFLOAT3& circleCenter, float circleRadius)
{
	if (circleRadius < 0.0f) return false;

	// ü•ª‚ÌŒü‚«‚Æ’·‚³
	const float dx = segEnd.x - segStart.x;
	const float dz = segEnd.z - segStart.z;
	const float lengthSquared = dx * dx + dz * dz;

	float t = 0.0f;

	if (lengthSquared > 0.000000001f)
	{
		// ‰~‚Ì’†S‚ÉÅ‚à‹ß‚¢ü•ªã‚ÌˆÊ’u‚ğ‹‚ß‚é
		const float toCenterX = circleCenter.x - segStart.x;
		const float toCenterZ = circleCenter.z - segStart.z;

		t = (toCenterX * dx + toCenterZ * dz) / lengthSquared;

		// ü•ª‚Ì”ÍˆÍ‚É§ŒÀ
		t = std::clamp(t, 0.0f, 1.0f);
	}

	const float closestX = segStart.x + dx * t;
	const float closestZ = segStart.z + dz * t;

	const float distanceX = circleCenter.x - closestX;
	const float distanceZ = circleCenter.z - closestZ;

	// •½•ûª‚ğg‚í‚¸‚É‹——£‚Ì“ñæ‚ğ”äŠr‚·‚é
    return distanceX * distanceX + distanceZ * distanceZ
		<= circleRadius * circleRadius;
}
