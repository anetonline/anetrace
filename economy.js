// ==========================
// economy.js
// ==========================
// Manages Race Bucks, daily bonus, contracts, garage, rental/trade system, upgrades.

// --- State ---
var raceBucks = 0;
var playerSponsorContracts = [];
var carGarage = []; // Each car: { id, name, upgrades: [], rentedUntil: timestamp }
var carRentalOffers = []; // Each: { carId, cost, expires }
var lastDailyBonusDate = null;
var tradeOffers = []; // { myCarId, partnerCarId, partnerId }

// --- Currency ---
function economy_earn(amount) {
    raceBucks += amount;
}
function economy_spend(amount) {
    if(raceBucks >= amount) raceBucks -= amount;
}

// --- Daily Login Bonus ---
function economy_awardDailyLoginBonus(player) {
    var todayStr = new Date().toISOString().slice(0, 10);
    if (lastDailyBonusDate !== todayStr) {
        raceBucks += 25; // Configurable
        lastDailyBonusDate = todayStr;
        // Display message/UI update in-game
        if (player) player.lastDailyBonusDate = todayStr;
    }
}

// --- Sponsor Contracts ---
function economy_completeSponsorContract(contractId, player) {
    var contract = playerSponsorContracts.find(c => c.id === contractId);
    if (contract && !contract.completed) {
        contract.completed = true;
        economy_earn(contract.reward);
        if (player) player.contractsCompleted = (player.contractsCompleted || 0) + 1;
        // Display message/UI
        return true;
    }
    return false;
}

// --- Car Garage ---
function economy_addCarToGarage(carObj) {
    carGarage.push(carObj);
}
function economy_rentCar(carId, durationSec) {
    var car = carGarage.find(c => c.id === carId);
    if (car) {
        car.rentedUntil = Date.now() + (durationSec * 1000);
        return true;
    }
    // Optionally, add rental offer flow here
    return false;
}

function economy_tradeCar(myCarId, partnerCarId, partnerId) {
    // Placeholder: Would actually move car ownership between players
    tradeOffers.push({ myCarId, partnerCarId, partnerId });
}

// --- Upgrades and Purchases ---
function economy_selectUpgradePath(carId, upgrades) {
    var car = carGarage.find(c => c.id === carId);
    if (car) {
        car.upgrades = upgrades.slice();
    }
}

// --- For HUD/UI ---
function economy_getHUDString() {
    return "Race Bucks: " + raceBucks + " | Garage: " + carGarage.length + " cars";
}

/*
Usage:
- On earning/spending: economy_earn(amount), economy_spend(amount)
- On race login: economy_awardDailyLoginBonus(player)
- On winning contract: economy_completeSponsorContract(contractId, player)
- Garage: economy_addCarToGarage(carObj), economy_rentCar(carId, durationSec)
- Trading: economy_tradeCar(myCarId, partnerCarId, partnerId)
- Upgrades: economy_selectUpgradePath(carId, upgrades)
- HUD: economy_getHUDString()
*/
