#pragma once

class Kurier;

class Zakaz
{
	private:
		static int global_id;
		int m_id;
		bool m_isSpecial{false};
		int m_weight{ 0 };

	public:
		Zakaz(int id = 0);
		~Zakaz() noexcept;
		static void GloballIDIncrement();
		void FormZakaz(bool isspec);
		void FormZakaz(bool isspec, int weight);
		void aliveStatus();
		int getID();
		void CheckAbility(Kurier&);
		bool IsSpecial();

		bool operator==(const Zakaz& other) const
		{
			return m_id == other.m_id;
		}
};