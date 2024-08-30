#pragma once
namespace Tensor {
	int getCircularIndex(int currentIndex, int size) {
		return (currentIndex % size + size) % size; // Handles negative indices
	}
}
