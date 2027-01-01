/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "tiberium.hh"
#include "vector.h"

class StorageClass
{
	public:
		StorageClass(void);
		~StorageClass(void) {};

		int Get_Total_Value(void) const;
		int Get_Total_Amount(void) const;
		int Get_Amount(int type) const;
		int Increase_Amount(int amount, int type);
		int Decrease_Amount(int amount, int type);
		int First_Used_Storage_Type(void) const;
		int Drain_Random_Storage(int amount);

		StorageClass operator+(StorageClass &that) const;
		StorageClass operator+=(StorageClass &that);
		StorageClass operator-(StorageClass &that) const;
		StorageClass operator-=(StorageClass &that);

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(StorageTypes);
		}

	private:
		struct StorageEntry
		{
			int Type;
			int Amount;

			template<typename S>
			void Serialize(S & stream)
			{
				stream.Serialize(Type);
				stream.Serialize(Amount);
			}

			bool operator==(const StorageEntry& that) const
			{
				return Type == that.Type;
			}
		};

		DynamicVectorClass<StorageEntry> StorageTypes;
};
