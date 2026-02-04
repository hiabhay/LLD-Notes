// In LLD, a Manager is a service / coordination layer whose job is to:
// 1. Own collections of entities
// 2. Enforce business rules around those entities
// 3. Provide use-case level APIs
// 4. Coordinate between multiple domain objects
//  - Not primarily for “newing” objects
//  - For managing lifecycle, consistency, and workflows

// When to create a manager? Any one is true:
// 1. You manage many instances
// 2. Business rules span multiple entities (e.g. “A restaurant can only accept orders if it’s open AND has delivery partners available.” : This dosen't belong to either restaurant or order)

// Managers and Orchestrators are often singletons because: They represent system-wide coordination and state, not domain data.

#ifndef RESTAURANT_MANAGER_H
#define RESTAURANT_MANAGER_H

#include <vector>
#include <string>
#include <algorithm>
#include "../models/Restaurant.h"
using namespace std;

class RestaurantManager {
private:
    vector<Restaurant*> restaurants;
    static RestaurantManager* instance;

    RestaurantManager() {
        // private constructor
    }

public:
    static RestaurantManager* getInstance() {
        if (!instance) {
            instance = new RestaurantManager();
        }
        return instance;
    }

    void addRestaurant(Restaurant* r) {
        restaurants.push_back(r);
    }

    vector<Restaurant*> searchByLocation(string loc) {
        vector<Restaurant*> result;
        transform(loc.begin(), loc.end(), loc.begin(), ::tolower);
        for (auto r : restaurants) {
            string rl = r->getLocation();
            transform(rl.begin(), rl.end(), rl.begin(), ::tolower);
            if (rl == loc) {
                result.push_back(r);
            }
        }
        return result;
    }
};

RestaurantManager* RestaurantManager::instance = nullptr;

#endif // RESTAURANT_MANAGER_H
