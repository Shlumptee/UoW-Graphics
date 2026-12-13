#pragma once
#include "Math.h"

#include <vector>
#include <iostream>
#include <cmath>
#include <minmax.h>
#include <map>
#include <string>

// Structs for storing skeleton and bones within
struct Bone
{
	std::string name;
	Matrix offset;
	int parentIndex;
};
struct Skeleton
{
	std::vector<Bone> bones;
	Matrix globalInverse;
};
// Values per frame for each bone
struct AnimationFrame
{
	std::vector <Vector3> positions;
	std::vector <Quaternion> rotations;
	std::vector <Vector3> scales;
};

class AnimationSequence
{
public:
	std::vector <AnimationFrame > frames;
	float ticksPerSecond;

	// Interpolation for rotations
	Vector3 interpolate(Vector3 p1, Vector3 p2, float t)
	{
		return ((p1 * (1.0f - t)) + (p2 * t));
	}
	Quaternion interpolate(Quaternion q1, Quaternion q2, float t)
	{
		return Slerp(q1, q2, t);
	}
	// Animation duration in seconds
	float duration()
	{
		return ((float)frames.size() / ticksPerSecond);
	}

	// Find a frame within an animation given a specific time
	void calcFrame(float t, int& frame, float& interpolationFact)
	{
		interpolationFact = t * ticksPerSecond;
		frame = (int)floorf(interpolationFact);
		interpolationFact = interpolationFact - (float)frame;
		frame = min(frame, frames.size() - 1);
	}

	// Get the next frame
	int nextFrame(int frame)
	{
		// Either next frame or end of animation
		return min(frame + 1, frames.size() - 1);
	}

	// Calculate global transformation of a bone from local space
	Matrix interpolateBoneToGlobal(Matrix* matrices, int baseFrame, float interpolationFact,
		Skeleton* skeleton, int boneIndex)
	{
		// Interpolate scale, rotation and translation
		Matrix scale;
		scale.Scale(interpolate(frames[baseFrame].scales[boneIndex],
			frames[nextFrame(baseFrame)].scales[boneIndex], interpolationFact));
		// Use quaternions for rotation
		Matrix rotation = interpolate(frames[baseFrame].rotations[boneIndex],
			frames[nextFrame(baseFrame)].rotations[boneIndex], interpolationFact).ToMatrix();
		Matrix translation;
		translation.Translate(interpolate(frames[baseFrame].positions[boneIndex],
			frames[nextFrame(baseFrame)].positions[boneIndex], interpolationFact));

		// Combine into a matrix
		Matrix local = translation * rotation * scale;

		// Combine transform of parented bone, if there is one
		if (skeleton->bones[boneIndex].parentIndex > -1)
		{
			Matrix global = matrices[skeleton->bones[boneIndex].parentIndex] * local;
			return global;
		}

		return local;
	}
};

class Animation
{
public:
	std::map<std::string, AnimationSequence> animations;
	Skeleton skeleton;

	// Find requested frame for a requested animation
	void calcFrame(std::string name, float t, int& frame, float& interpolationFact)
	{
		animations[name].calcFrame(t, frame, interpolationFact);
	}

	// Calculate global transformation of a bone
	Matrix interpolateBoneToGlobal(std::string name, Matrix* matrices, int baseFrame, float
		interpolationFact, int boneIndex)
	{
		return animations[name].interpolateBoneToGlobal(matrices, baseFrame,
			interpolationFact, &skeleton, boneIndex);
	}

	// Convert calculated global bone transformations to matrix that will be passed to shader
	void calcFinalTransforms(Matrix* matrices)
	{
		for (int i = 0; i < bonesSize(); i++)
		{
			matrices[i] = matrices[i] * skeleton.bones[i].offset * skeleton.globalInverse;
		}
	}

	int bonesSize()
	{
		return skeleton.bones.size();
	}
};

class AnimationInstance
{
public:
	Animation* animation;
	std::string currentAnimation = "";
	float t = 0.0f;
	Matrix matrices[256];

	// Reset animation
	void resetAnimationTime()
	{
		t = 0.0f;
	}

	// Check if animation has reached the final frame
	bool animationFinished()
	{
		if (t > animation->animations[currentAnimation].duration())
		{
			return true;
		}
		return false;
	}

	void Init(Animation* _animation, std::string name)
	{
		animation = _animation;
		currentAnimation = name;
		t = 0.0f;
	}

	void update(std::string name, float dt)
	{
		// Continue if still using the current animation
		if (name == currentAnimation)
		{
			t += dt;
		}
		// Reset animation timer
		else
		{
			currentAnimation = name;
			t = 0.0f;
		}
		// Loops animation
		if (animationFinished() == true) { resetAnimationTime(); }
		int frame = 0;
		float interpolationFact = 0;

		// Find current frame
		animation->calcFrame(name, t, frame, interpolationFact);

		// Calculate global transformation of every bone
		for (int i = 0; i < animation->bonesSize(); i++)
		{
			matrices[i] = animation->interpolateBoneToGlobal(name, matrices, frame, interpolationFact, i);
		}
		animation->calcFinalTransforms(matrices);
	}
};