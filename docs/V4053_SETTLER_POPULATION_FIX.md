# v4.0.53 Settler population eligibility

Fixed canTrainSettler: an existing Settler anywhere in the civilization no longer prevents cities with sufficient population from training another.

Eligibility remains population >= expansionThreshold(city), where expansionThreshold is 5 + the number of colonies founded by this city + its active Settlers. Population exactly equal to the threshold is eligible.

Population 1 cannot train any unit. Production and rush buying use the same eligibility check.

Example: a population-7 city with no more than two colony/active-Settler reservations can train a Settler. If it has three reservations, its threshold is 8.

Not compiled or playtested in this environment.
