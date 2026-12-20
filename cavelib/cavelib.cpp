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

// ASSET CLASS *********************************

cave::ASSET::ASSET(assets _type, float _sx, float _sy)
{
	type = _type;
	
	rect.left = _sx;
	rect.right = rect.left + 32.0f;

	rect.top = _sy;
	rect.bottom = rect.top + 32.0f;
}

float cave::ASSET::get_opacity()
{
	--delay;
	if (delay <= 0)
	{
		delay = max_delay;
		opacity -= 0.1f;
	}
	
	return opacity;
}
bool cave::ASSET::is_active() const
{
	return active;
}
void cave::ASSET::set_inactive()
{
	active = false;
}

cave::ASSET* cave::ASSET::create(assets type, float sx, float sy)
{
	return new ASSET(type, sx, sy);
}

////////////////////////////////////////////////