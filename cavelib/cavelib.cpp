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

// SHOT CLASS *********************************

cave::SHOT::SHOT(float _sx, float _sy, float _ex, float _ey, int _init_damage) :PROTON(_sx, _sy, 15.0f, 15.0f)
{
	damage = _init_damage;

	set_path(_ex, _ey);
}

void cave::SHOT::Release()
{
	delete this;
}

bool cave::SHOT::move(float gear)
{
	float my_speed = speed + gear / 5.0f;

	start.x += my_speed * path_vector_delta_x;
	start.y += my_speed * path_vector_delta_y;

	set_edges();
	
	if (end.x <= 0 || start.x >= scr_width || end.y <= sky || start.y >= ground)return false;

	return true;
}

cave::SHOT* cave::SHOT::create(float sx, float sy, float ex, float ey, int init_damage)
{
	return new SHOT(sx, sy, ex, ey, init_damage);
}

///////////////////////////////////////////////

// FIELD CLASS ********************************

cave::FIELD::FIELD(fields _what_type, float _sx, float _sy) :PROTON(_sx, _sy)
{
	type = _what_type;

	switch (type)
	{
	case fields::cave1:
		new_dims(1000.0f, 700.0f);
		max_frames = 17;
		frame_delay = 4;
		break;

	case fields::cave2:
		new_dims(1000.0f, 700.0f);
		max_frames = 110;
		frame_delay = 1;
		break;

	case fields::cave3:
		new_dims(1000.0f, 700.0f);
		max_frames = 28;
		frame_delay = 3;
		break;

	case fields::intro:
		new_dims(1000.0f, 800.0f);
		max_frames = 39;
		frame_delay = 2;
		break;

	case fields::pause:
		new_dims(1000.0f, 800.0f);
		max_frames = 80;
		frame_delay = 1;
		break;

	case fields::silver_stalactyte:
		new_dims(41.0f, 200.0f);
		break;

	case fields::gold_stalactyte:
		new_dims(51.0f, 250.0f);
		break;

	case fields::silver_stalagmyte:
		new_dims(41.0f, 200.0f);
		break;

	case fields::gold_stalagmyte:
		new_dims(51.0f, 250.0f);
		break;
	}

	max_frame_delay = frame_delay;
}
	
int cave::FIELD::get_frame()
{
	--frame_delay;

	if (frame_delay <= 0)
	{
		frame_delay = max_frame_delay;

		++frame;

		if (frame > max_frames)frame = 0;
	}
	
	return frame;
}

void cave::FIELD::Release()
{
	delete this;
}

bool cave::FIELD::move(float gear, dirs to_where)
{
	float my_speed = nature_speed + gear / 10.0f;
	
	switch (to_where)
	{
	case dirs::left:
		start.x -= my_speed;
		set_edges();
		if (end.x <= -scr_width)return false;
		break;

	case dirs::right:
		start.x += my_speed;
		set_edges();
		if (start.x >= 2.0f * scr_width)return false;
		break;
	}

	return true;
}

cave::FIELD* cave::FIELD::create(fields what_type, float sx, float sy)
{
	return new FIELD(what_type, sx, sy);
}

///////////////////////////////////////////////

// HERO CLASS *********************************

cave::HERO::HERO(float _sx, float _sy) :PROTON(_sx, _sy, 90.0f, 81.0f) {};
	
int cave::HERO::get_frame()
{
	--frame_delay;

	if (frame_delay <= 0)
	{
		frame_delay = max_frame_delay;

		++frame;

		if (frame > max_frames)frame = 0;
	}

	return frame;
}

void cave::HERO::move(float gear)
{
	if (!moving)return;

	float my_speed = speed + gear / 10.0f;
	
	start.x += my_speed * path_vector_delta_x;
	start.y += my_speed * path_vector_delta_y;

	set_edges();

	if (start.x <= 0)
	{
		start.x = 0;
		set_edges();
		moving = false;
	}
	if (end.x >= scr_width)
	{
		end.x = scr_width;
		start.x = end.x - _width;
		set_edges();
		moving = false;
	}
	if (start.y <= sky)
	{
		start.y = sky;
		set_edges();
		moving = false;
	}
	if (end.y >= ground)
	{
		end.y = ground;
		start.y = end.y - _height;
		set_edges();
		moving = false;
	}
}

float cave::HERO::get_move_ex() const
{
	return move_ex;
}

void cave::HERO::Release()
{
	delete this;
}

cave::HERO* cave::HERO::create(float sx, float sy)
{
	return new HERO(sx, sy);
}

///////////////////////////////////////////////

// EVIL CLASS *********************************

cave::EVIL::EVIL(evils _what_type, float _sx, float _sy) :PROTON(_sx, _sy)
{
	type = _what_type;

	switch (type)
	{
	case evils::small_fighter:
		new_dims(80.0f, 42.0f);
		max_frames = 9;
		frame_delay = 8;
		damage = 5;
		attack_delay = 80;
		lifes = 80;
		armor = 0;
		speed = 1.0f;
		break;

	case evils::fighter:
		new_dims(100.0f, 84.0f);
		max_frames = 5;
		frame_delay = 13;
		damage = 8;
		attack_delay = 90;
		lifes = 90;
		armor = 0;
		speed = 0.8f;
		break;

	case evils::cruiser:
		new_dims(100.0f, 100.0f);
		max_frames = 3;
		frame_delay = 25;
		damage = 10;
		attack_delay = 100;
		lifes = 100;
		armor = 1;
		speed = 0.5f;
		break;

	case evils::boss1:
		new_dims(152.0f, 100.0f);
		max_frames = 5;
		frame_delay = 13;
		damage = 15;
		attack_delay = 120;
		lifes = 500;
		armor = 3;
		speed = 0.4f;
		break;

	case evils::boss2:
		new_dims(108.0f, 150.0f);
		max_frames = 1;
		frame_delay = 30;
		damage = 15;
		attack_delay = 120;
		lifes = 500;
		armor = 3;
		speed = 0.4f;
		break;
	}

	max_frame_delay = frame_delay;
	max_attack_delay = attack_delay;

	float temp_target_x{ scr_width };
	float temp_target_y{ ground };

	if (center.x > scr_width / 2.0f)temp_target_x = 0;
	if (center.y > scr_height / 2.0f)temp_target_y = sky;
	set_path(temp_target_x, temp_target_y);
}

void cave::EVIL::move(float gear)
{
	float my_speed{ speed + gear / 10.0f };

	dirs temp_x_dir{ dirs::stop };
	
	if (move_sx > move_ex)temp_x_dir = dirs::left;
	else if (move_sx < move_ex)temp_x_dir = dirs::right;
	else temp_x_dir = dirs::stop;

	if (temp_x_dir == dirs::left)
	{
		if (move_sy < move_ey)dir = dirs::down_left;
		else if (move_sy > move_ey)dir = dirs::up_left;
		else dir = dirs::left;
	}
	else if (temp_x_dir == dirs::right)
	{
		if (move_sy < move_ey)dir = dirs::down_right;
		else if (move_sy > move_ey)dir = dirs::up_right;
		else dir = dirs::right;
	}
	else if (temp_x_dir == dirs::stop)
	{
		if (move_sy < move_ey)dir = dirs::down;
		else if (move_sy > move_ey)dir = dirs::up;
		else dir = dirs::stop;
	}

	start.x += my_speed * path_vector_delta_x;
	start.y += my_speed * path_vector_delta_y;
	set_edges();
	set_move_angle();
}

int cave::EVIL::get_frame()
{
	--frame_delay;

	if (frame_delay <= 0)
	{
		frame_delay = max_frame_delay;

		++frame;

		if (frame > max_frames)frame = 0;
	}

	return frame;
}
int cave::EVIL::attack()
{
	--attack_delay;

	if (attack_delay <= 0)
	{
		attack_delay = max_attack_delay;
		return damage;
	}
	
	return 0;
}

float cave::EVIL::get_move_ex() const
{
	return move_ex;
}
float cave::EVIL::get_move_ey() const
{
	return move_ey;
}

void cave::EVIL::Release()
{
	delete this;
}

cave::EVIL* cave::EVIL::create(evils what_type, float sx, float sy)
{
	return new EVIL(what_type, sx, sy);
}

///////////////////////////////////////////////

// FUNCTIONS **********************************

bool cave::Intersect(D2D1_RECT_F first, D2D1_RECT_F second)
{
	return(!(first.left >= second.right || first.right <= second.left || first.top >= second.bottom
		|| first.bottom <= second.top));
}

float cave::Distance(D2D1_POINT_2F first, D2D1_POINT_2F second)
{
	float a = (float)(pow(abs(second.x - first.x), 2));
	float b = (float)(pow(abs(second.y - first.y), 2));

	return (float)(sqrt(a + b));
}

void cave::Sort(BAG<D2D1_RECT_F>& bag, D2D1_POINT_2F ref)
{
	if (bag.size() < 2)return;
	else
	{
		bool finished{ false };

		while (!finished)
		{
			finished = true;

			for (size_t i = 0; i < bag.size() - 1; ++i)
			{
				D2D1_POINT_2F bag_point{ bag[i].left + (bag[i].right - bag[i].left) / 2.0f };
				D2D1_POINT_2F next_bag_point{ bag[i + 1].left + (bag[i + 1].right - bag[i + 1].left) / 2.0f };

				if (Distance(bag_point, ref) > Distance(next_bag_point, ref))
				{
					finished = false;

					D2D1_RECT_F temp{ bag[i] };

					bag[i] = bag[i + 1];
					bag[i + 1] = temp;
				}
			}
		}
	}
}

void cave::AINextMove(EVIL*& evil, BAG<D2D1_RECT_F>& assets, BAG<D2D1_RECT_F>& obstacles, D2D1_POINT_2F hero_center)
{
	if (evil->action == actions::attack)
	{
		if (Distance(evil->center, hero_center) <= 150.0f)return;
		else
		{
			float temp_x = scr_width;
			float temp_y = ground;

			if (evil->center.x > scr_width / 2.0f)temp_x = 0;
			if (evil->center.y > scr_height / 2.0f)temp_y = sky;

			evil->set_path(temp_x, temp_y);
			evil->set_move_angle();
			evil->action = actions::patrol;
			return;
		}
	}
	else if (evil->action == actions::move)
	{
		if (Distance(evil->center, hero_center) <= 150.0f)
		{
			evil->action = actions::attack;
			return;
		}
		else if (!obstacles.empty())
		{
			Sort(obstacles, evil->center);

			D2D1_POINT_2F nearest_obstacle{ D2D1_POINT_2F(obstacles.front().left
				+ (obstacles.front().right - obstacles.front().left) / 2.0f, obstacles.front().top
				+ (obstacles.front().bottom - obstacles.front().top) / 2.0f) };

			if (Distance(evil->center, nearest_obstacle) <= 150.0f)
			{
				float temp_x = evil->get_move_ex();
				
				if (evil->center.y <= obstacles.front().bottom + 100.0f) evil->set_path(evil->center.x, ground);
				else if (evil->center.y >= obstacles.front().top - 100.0f) evil->set_path(evil->center.x, sky);
				else evil->set_path(temp_x, evil->center.y);
				
				evil->set_move_angle();
				evil->action = actions::move;
				return;
			}
		}
		else if (!assets.empty())
		{
			Sort(assets, evil->center);

			D2D1_POINT_2F nearest_asset{ D2D1_POINT_2F(assets.front().left
				+ (assets.front().right - assets.front().left) / 2.0f, assets.front().top
				+ (assets.front().bottom - assets.front().top) / 2.0f) };

			if (Distance(evil->center, nearest_asset) <= 150.0f)
			{
				evil->set_path(nearest_asset.x, nearest_asset.y);
				evil->set_move_angle();

				evil->action = actions::move;
			}
		}
		else if (evil->dir == dirs::stop)
		{
			float temp_x = scr_width;
			float temp_y = ground;

			if (evil->center.x > scr_width / 2.0f)temp_x = 0;
			if (evil->center.y > scr_height / 2.0f)temp_y = sky;

			evil->set_path(temp_x, temp_y);
			evil->set_move_angle();
			evil->action = actions::patrol;
			return;
		}
	}
	else if (evil->action == actions::patrol)
	{
		if (Distance(evil->center, hero_center) <= 150.0f)
		{
			evil->action = actions::attack;
			return;
		}
		else if (!obstacles.empty())
		{
			Sort(obstacles, evil->center);

			D2D1_POINT_2F nearest_obstacle{ D2D1_POINT_2F(obstacles.front().left
				+ (obstacles.front().right - obstacles.front().left) / 2.0f, obstacles.front().top
				+ (obstacles.front().bottom - obstacles.front().top) / 2.0f) };

			if (Distance(evil->center, nearest_obstacle) <= 150.0f)
			{
				float temp_x = evil->get_move_ex();

				if (evil->center.y <= obstacles.front().bottom + 100.0f) evil->set_path(evil->center.x, ground);
				else if (evil->center.y >= obstacles.front().top - 100.0f) evil->set_path(evil->center.x, sky);
				else evil->set_path(temp_x, evil->center.y);

				evil->set_move_angle();
				evil->action = actions::move;
				return;
			}
		}
		else if (!assets.empty())
		{
			Sort(assets, evil->center);

			D2D1_POINT_2F nearest_asset{ D2D1_POINT_2F(assets.front().left
				+ (assets.front().right - assets.front().left) / 2.0f, assets.front().top
				+ (assets.front().bottom - assets.front().top) / 2.0f) };

			if (Distance(evil->center, nearest_asset) <= 150.0f)
			{
				evil->set_path(nearest_asset.x, nearest_asset.y);
				evil->set_move_angle();

				evil->action = actions::move;
			}
		}
		else if (evil->dir == dirs::stop)
		{
			float temp_x = scr_width;
			float temp_y = ground;

			if (evil->center.x > scr_width / 2.0f)temp_x = 0;
			if (evil->center.y > scr_height / 2.0f)temp_y = sky;

			evil->set_path(temp_x, temp_y);
			evil->set_move_angle();
			evil->action = actions::patrol;
			return;
		}
	}
	else if (evil->action == actions::stop)
	{
		float temp_x = scr_width;
		float temp_y = ground;

		if (evil->center.x > scr_width / 2.0f)temp_x = 0;
		if (evil->center.y > scr_height / 2.0f)temp_y = sky;

		evil->set_path(temp_x, temp_y);
		evil->set_move_angle();
		evil->action = actions::patrol;
		return;
	}
}