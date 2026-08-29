#pragma once
#include <vector>

// Best single buy/sell: buy on one day, sell on a LATER day, maximise the
// difference. Returns 0 when no profitable trade exists.
float max_profit(const std::vector<float>& prices);

void run_max_profit();
void max_profit_playground();
