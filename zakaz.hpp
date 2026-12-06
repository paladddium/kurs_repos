#pragma once

class Kurier;

class Zakaz
{
	private:
		static int global_id;
		int m_id;
		bool m_isSpecial{false};

	public:
		Zakaz(int id = 0);
		~Zakaz() noexcept;
		static void GloballIDIncrement();
		void FormZakaz(bool isspec = false);
		void aliveStatus();
		int getID();
		void CheckAbility(Kurier&);
		bool IsSpecial();
};