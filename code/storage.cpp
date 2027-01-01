/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "storage.h"

#include "ccrand.h"
#include "tiberium.h"
#include "vector.h"

#include <map>


StorageClass::StorageClass(void)
{	
}


int StorageClass::Get_Total_Value(void) const
{
	int total = 0;

	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto storage_type = StorageTypes[i];
		total += storage_type.Amount * Tiberiums[storage_type.Type]->CreditValue;
	}

	return(total);
}


int StorageClass::Get_Total_Amount(void) const
{
	int total = 0;

	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto storage_type = StorageTypes[i];
		total += storage_type.Amount;
	}

	return(total);
}


int StorageClass::Get_Amount(int type) const
{
	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto & storage_type = StorageTypes[i];

		if (storage_type.Type == type) {
			return storage_type.Amount;
		}
	}

	return(0);
}


int StorageClass::Increase_Amount(int amount, int type)
{
	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto & storage_type = StorageTypes[i];

		if (storage_type.Type == type) {
			storage_type.Amount += amount;
			return storage_type.Amount;
		}
	}
	
	StorageTypes.Add({type, amount});
	return(amount);
}


/// <summary>
/// Returns how much was removed. This is less than requested if the slot doesn't have enough.
/// </summary>
int StorageClass::Decrease_Amount(int amount, int type)
{
	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto & storage_type = StorageTypes[i];

		if (storage_type.Type == type) {
			if (storage_type.Amount <= amount) {
				amount = storage_type.Amount;
				StorageTypes.Delete(storage_type);
			} else {
				storage_type.Amount -= amount;
			}

			return(amount);
		}
	}

	return(0);
}


/// <summary>
/// Randomly picks a storage type using amounts as weights.
/// The picked type is then drained the specified amount, reducing its chances to be picked the next time.
/// A type that has been completely drained is removed from the storage vector.
/// Any remaining amount after a type has been drained is discarded.
/// </summary>
int StorageClass::Drain_Random_Storage(int amount)
{
	std::map<int, StorageEntry*> weightMap;
	int sum = 0;

	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto & type = StorageTypes[i];
		sum += type.Amount;
		weightMap[sum] = &type;
	}

	if (sum <= 0) return(-1);

	int roll = Random_Pick(1, sum);
	auto it = weightMap.lower_bound(roll);

	if (it != weightMap.end()) {
		auto type = it->second;

		Decrease_Amount(amount, type->Type);
		return type->Type;
	}

	return(-1);
}


StorageClass StorageClass::operator+(StorageClass &that) const
{
	StorageClass tmp;

	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto & storage_type = StorageTypes[i];
		tmp.Increase_Amount(storage_type.Amount, storage_type.Type);
	}

	for (int i = 0; i < that.StorageTypes.Count(); i++) {
		auto & storage_type = StorageTypes[i];
		tmp.Increase_Amount(storage_type.Amount, storage_type.Type);
	}

	return(tmp);
}


StorageClass StorageClass::operator+=(StorageClass &that)
{
	for (int i = 0; i < that.StorageTypes.Count(); i++) {
		auto & storage_type = that.StorageTypes[i];
		Increase_Amount(storage_type.Amount, storage_type.Type);
	}

	return(*this);
}


StorageClass StorageClass::operator-(StorageClass &that) const
{
	StorageClass tmp;

	for (int i = 0; i < StorageTypes.Count(); i++) {
		auto & storage_type = StorageTypes[i];
		tmp.Decrease_Amount(storage_type.Amount, storage_type.Type);
	}

	for (int i = 0; i < that.StorageTypes.Count(); i++) {
		auto & storage_type = StorageTypes[i];
		tmp.Decrease_Amount(storage_type.Amount, storage_type.Type);
	}

	return(tmp);
}


StorageClass StorageClass::operator-=(StorageClass &that)
{
	for (int i = 0; i < that.StorageTypes.Count(); i++) {
		auto & storage_type = that.StorageTypes[i];
		Decrease_Amount(storage_type.Amount, storage_type.Type);
	}

	return(*this);
}


/// <summary>
/// Returns -1 if the storage is empty.
/// </summary>
int StorageClass::First_Used_Storage_Type(void) const
{
	if (StorageTypes.Count() > 0) {
		return (StorageTypes[0].Type);
	}

	return(-1);
}
