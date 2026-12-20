#include "pch.h"
#include "cavelib.h"

// EXCEPTION CLASS *****************************

cave::EXCEPTION::EXCEPTION(int what_happened)
{
	error = what_happened;
}

const wchar_t* cave::EXCEPTION::eGet() const
{
	switch (error)
	{
	case ERR_INDEX:
		return L"Bad index passed to the BAG container !";

	case ERR_ITERATOR:
		return L"Bad iterator passed to the BAG container !";

	case ERR_PARAM:
		return L"Bad parameter passed to the BAG container !";

	case ERR_PTR:
		return L"Bad pointer of the BAG container !";
	}

	return L"Unknown error occured in the BAG container !";
}

////////////////////////////////////////////////

// RANDIT CLASS *****************************

cave::RANDIT::RANDIT()
{
	std::random_device rd{};
	std::seed_seq sq{ rd(),rd(), rd(), rd(), rd(), rd(), rd(), rd() };

	twister = new std::mt19937(sq);
}
cave::RANDIT::~RANDIT()
{
	if (twister)delete twister;
}

int cave::RANDIT::operator() (int min, int max)
{
	if (max <= min)return -1;

	std::uniform_int_distribution distrib(min, max);

	return distrib(*twister);
}
float cave::RANDIT::operator() (float min, float max)
{
	if (max <= min)return -1.0f;

	std::uniform_real_distribution<float> distrib(min, max);

	return distrib(*twister);
}

////////////////////////////////////////////////