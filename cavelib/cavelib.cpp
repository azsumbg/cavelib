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

// PROTON CLASS *******************************

cave::PROTON::PROTON()
{
	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	start.x = 0;
	start.y = 0;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.right = end.x;
	rect.top = start.y;
	rect.bottom = end.y;
}
cave::PROTON::PROTON(float first_x, float first_y)
{
	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	start.x = first_x;
	start.y = first_y;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.right = end.x;
	rect.top = start.y;
	rect.bottom = end.y;
}
cave::PROTON::PROTON(float first_x, float first_y, float width, float height)
{
	_width = width;
	_height = height;

	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	start.x = first_x;
	start.y = first_y;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.right = end.x;
	rect.top = start.y;
	rect.bottom = end.y;
}
cave::PROTON::PROTON(D2D1_POINT_2F init_point, float width, float height)
{
	_width = width;
	_height = height;

	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	start.x = init_point.x;
	start.y = init_point.y;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.right = end.x;
	rect.top = start.y;
	rect.bottom = end.y;
}

void cave::PROTON::set_edges()
{
	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.right = end.x;
	rect.top = start.y;
	rect.bottom = end.y;
}
void cave::PROTON::new_dims(float new_x, float new_y)
{
	_width = new_x;
	_height = new_y;

	x_rad = _width / 2.0f;
	y_rad = _height / 2.0f;

	center.x = start.x + x_rad;
	center.y = start.y + y_rad;

	end.x = start.x + _width;
	end.y = start.y + _height;

	rect.left = start.x;
	rect.right = end.x;
	rect.top = start.y;
	rect.bottom = end.y;
}

void cave::PROTON::set_width(float new_width)
{
	_width = new_width;
	
	x_rad = _width / 2.0f;
	
	center.x = start.x + x_rad;
	
	end.x = start.x + _width;
	
	rect.right = end.x;
}
void cave::PROTON::set_height(float new_height)
{
	_height = new_height;

	y_rad = _height / 2.0f;

	center.y = start.y + y_rad;

	end.y = start.y + _height;

	rect.bottom = end.y;
}

float cave::PROTON::get_width() const
{
	return _width;
}
float cave::PROTON::get_height() const
{
	return _height;
}
float cave::PROTON::get_move_angle() const
{
	return move_angle;
}

void cave::PROTON::set_path(float target_x, float target_y)
{
	move_sx = start.x;
	move_sy = start.y;

	move_ex = target_x;
	move_ey = target_y;

	float path_delta_x{ move_ex - move_sx };
	float path_delta_y{ move_ey - move_sy };

	float vector_delta{ (float)(sqrt(pow(path_delta_x, 2) + pow(path_delta_y, 2))) };

	path_vector_delta_x = path_delta_x / vector_delta;
	path_vector_delta_y = path_delta_y / vector_delta;
}
void cave::PROTON::set_move_angle()
{
	float delta_x = move_ex - move_sx;
	float delta_y = move_ey - move_sy;

	move_angle = atan2f(delta_y, delta_x) * (180.0f / 3.1415f);
}

///////////////////////////////////////////////