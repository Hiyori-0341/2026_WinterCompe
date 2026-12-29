#pragma once

class Health;

// 消耗品の効果が使用できる対象
struct ConsumableUseContext
{
	Health& health;
};

class ConsumableItem
{
public:
	virtual ~ConsumableItem() = default;

	// 効果を適用した場合にtrueを返す
	virtual  bool Use(ConsumableUseContext& context) const = 0;

};