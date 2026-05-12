
struct Walls
{
	static glm::mat4 worldMatrix;

	static constexpr int gWallTexture = 0;
	static constexpr int gFloorTexture = 1;
	static constexpr int gCeilingTexture = 2;
	
	static GLuint textures[3];

	static bool LoadTextures()
	{
		textures[gWallTexture] = Texture::LoadTexture("../data/wall_color_map.jpg");
		textures[gFloorTexture] = Texture::LoadTexture("../data/stone_color_map.jpg");
		textures[gCeilingTexture] = Texture::LoadTexture("../data/wood_color_map.jpg");
		return true;
	}
};

struct RoomData
{
	// ---

	static constexpr float ROOM_SIZE_X = 256.0f;
	static constexpr float ROOM_SIZE_Y = 128.0f;
	static constexpr float ROOM_SIZE_Z = 256.0f;
	static constexpr float ROOM_SIZE_X_HALF = ROOM_SIZE_X * 0.5f;
	static constexpr float ROOM_SIZE_Y_HALF = ROOM_SIZE_Y * 0.5f;
	static constexpr float ROOM_SIZE_Z_HALF = ROOM_SIZE_Z * 0.5f;

	static constexpr float ROOM_WALL_TILE_U = 4.0f;
	static constexpr float ROOM_WALL_TILE_V = 2.0f;
	static constexpr float ROOM_FLOOR_TILE_U = 4.0f;
	static constexpr float ROOM_FLOOR_TILE_V = 4.0f;
	static constexpr float ROOM_CEILING_TILE_U = 4.0f;
	static constexpr float ROOM_CEILING_TILE_V = 4.0f;

	static constexpr uint32 VERTEXCOUNT = 36;

	Vertex vertices[VERTEXCOUNT] =
	{
		// Wall: +Z face																					 
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  0.0f, -1.0f),glm::vec2(0.0f, 0.0f),								},
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  0.0f, -1.0f),glm::vec2(ROOM_WALL_TILE_U, 0.0f),					},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  0.0f, -1.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  0.0f, -1.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  0.0f, -1.0f),glm::vec2(0.0f, ROOM_WALL_TILE_V),					},
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  0.0f, -1.0f),glm::vec2(0.0f, 0.0f),								},

		// Wall: -Z face																					 
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  0.0f,  1.0f),glm::vec2(0.0f, 0.0f),								},
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  0.0f,  1.0f),glm::vec2(ROOM_WALL_TILE_U, 0.0f),					},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  0.0f,  1.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  0.0f,  1.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  0.0f,  1.0f),glm::vec2(0.0f, ROOM_WALL_TILE_V),					},
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  0.0f,  1.0f),glm::vec2(0.0f, 0.0f),								},

		// Wall: -X face																					 
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(1.0f,  0.0f,  0.0f),glm::vec2(0.0f, 0.0f),								},
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(1.0f,  0.0f,  0.0f),glm::vec2(ROOM_WALL_TILE_U, 0.0f),					},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(1.0f,  0.0f,  0.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(1.0f,  0.0f,  0.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(1.0f,  0.0f,  0.0f),glm::vec2(0.0f, ROOM_WALL_TILE_V),					},
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(1.0f,  0.0f,  0.0f),glm::vec2(0.0f, 0.0f),								},

		// Wall: +X face																					 
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(-1.0f,  0.0f,  0.0f),glm::vec2(0.0f, 0.0f),								},
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(-1.0f,  0.0f,  0.0f),glm::vec2(ROOM_WALL_TILE_U, 0.0f),					},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(-1.0f,  0.0f,  0.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(-1.0f,  0.0f,  0.0f),glm::vec2(ROOM_WALL_TILE_U, ROOM_WALL_TILE_V),		},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(0.0f, ROOM_WALL_TILE_V),					},
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(-1.0f,  0.0f,  0.0f), glm::vec2(0.0f, 0.0f),								},

		// Ceiling: +Y face																					
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(0.0f, -1.0f,  0.0f),glm::vec2(0.0f, 0.0f),								},
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(0.0f, -1.0f,  0.0f),glm::vec2(ROOM_CEILING_TILE_U, 0.0f),				},
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(0.0f, -1.0f,  0.0f),glm::vec2(ROOM_CEILING_TILE_U, ROOM_CEILING_TILE_V),},
		{glm::vec3(ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(0.0f, -1.0f,  0.0f),glm::vec2(ROOM_CEILING_TILE_U, ROOM_CEILING_TILE_V),},
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(0.0f, -1.0f,  0.0f),glm::vec2(0.0f, ROOM_CEILING_TILE_V),				},
		{glm::vec3(-ROOM_SIZE_X_HALF,  ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(0.0f, -1.0f,  0.0f),glm::vec2(0.0f, 0.0f),								},

		// Floor: -Y face																					 
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  1.0f,  0.0f),glm::vec2(0.0f, 0.0f),								},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  1.0f,  0.0f),glm::vec2(ROOM_FLOOR_TILE_U, 0.0f),					},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  1.0f,  0.0f),glm::vec2(ROOM_FLOOR_TILE_U, ROOM_FLOOR_TILE_V),	},
		{glm::vec3(ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),		glm::vec3(0.0f,  1.0f,  0.0f),glm::vec2(ROOM_FLOOR_TILE_U, ROOM_FLOOR_TILE_V),	},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF, -ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  1.0f,  0.0f),glm::vec2(0.0f, ROOM_FLOOR_TILE_V),					},
		{glm::vec3(-ROOM_SIZE_X_HALF, -ROOM_SIZE_Y_HALF,  ROOM_SIZE_Z_HALF),	glm::vec3(0.0f,  1.0f,  0.0f),glm::vec2(0.0f, 0.0f),								}
	};

};

struct Light
{
	vec3 position{ 0.f, 0.f, 0.f };
	float range{ 1.f };
	vec3 color{ 1.f, 1.f, 1.f };
	float intensity{ 1.f };
};

struct SphereLight
{
	static constexpr float LIGHT_OBJECT_LAUNCH_ANGLE = 45.0f;
	static constexpr float LIGHT_OBJECT_SPEED = 32.0f;
	static constexpr float LIGHT_RADIUS_MAX = 10.f;
	static constexpr float LIGHT_RADIUS_MIN = 0.5f;

	// transform
	glm::mat4 worldMatrix;
	glm::vec3 position;
	glm::vec3 velocity;
	float radius;

	void initialize(Light& light);
	void update(float dt);

	uint32_t meshId;
};

void SphereLight::initialize(Light& light)
{
	// direction aleatoire calculee dans le repere polaire puis transposee dans le repere cartesien
	worldMatrix = glm::mat4(1.0f);
	// la distribution n'est pas terrible ici, tres forte chance que les valeurs soient tres concentrees au centre
	float rho = LIGHT_OBJECT_SPEED + 0.5f * (LIGHT_OBJECT_SPEED * (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)));
	float phi = glm::radians(LIGHT_OBJECT_LAUNCH_ANGLE * (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)));
	float theta = glm::radians(360.0f * (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)));

	velocity.x = rho * cosf(phi) * cosf(theta);
	velocity.y = rho * sinf(phi);
	velocity.z = rho * cosf(phi) * sinf(theta);

	// idem 
	glm::vec4 randomColor(static_cast<float>(rand()) / static_cast<float>(RAND_MAX), static_cast<float>(rand()) / static_cast<float>(RAND_MAX), static_cast<float>(rand()) / static_cast<float>(RAND_MAX), 1.0f);
	light.range = std::max(LIGHT_RADIUS_MIN, LIGHT_RADIUS_MAX * static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 2.0f);
	light.color = randomColor;
	light.intensity = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
	//light.range = 1.f;
	radius = light.range;
}

void SphereLight::update(float dt)
{
	if (dt > 1.f / 10.f)
		dt = 1.f / 10.f;

	position += velocity * dt;

	float LimitX = (RoomData::ROOM_SIZE_X_HALF - radius);
	float LimitY = (RoomData::ROOM_SIZE_Y_HALF - radius);
	float LimitZ = (RoomData::ROOM_SIZE_Z_HALF - radius);
	
	if (position.x < -LimitX || position.x > LimitX) {
		//position.x = (velocity.x < 0.f) ? -LimitX : LimitX;
		velocity.x = -velocity.x;
	}

	if (position.y < -LimitY || position.y > LimitY) {
		//position.y = (velocity.y < 0.f) ? -LimitY : LimitY;
		velocity.y = -velocity.y;
	}

	if (position.z < -LimitZ || position.z > LimitZ) {
		//position.z = (velocity.z < 0.f) ? -LimitZ : LimitZ;
		velocity.z = -velocity.z;
	}

	worldMatrix[3].x = position.x;
	worldMatrix[3].y = position.y;
	worldMatrix[3].z = position.z;
}
