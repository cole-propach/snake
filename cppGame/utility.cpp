int clamp(int min, int val, int max) {
	if (val > max) return max;
	if (val < min) return min;
	return val;
}

void wait(int waitTime) {
	while (waitTime > 0) {
		waitTime--;
	}
}