/**
 * This is the Math library for the TenTrillion.
 * Allowing you to do Vector, Trigonometry and other Mathematical operations.
 */

#ifndef TENTRILLIONGAMEENGINE_TENTRILLIONMATH_HPP
#define TENTRILLIONGAMEENGINE_TENTRILLIONMATH_HPP

/**
 * @brief The TenTrillion Basic Math Class.
 *
 */
class tentrillion_basic_math {
  public:
	/**
	 * @brief Clamp value between the two values specified by the type
	 * parameter.
	 *
	 * @tparam T The typename to use when doing a clamp operation.
	 * @param value The current value of the object.
	 * @param min The minimum value of the object.
	 * @param max The maximum value of the object.
	 * @return T The object, clamped between minimum and maximum values.
	 */
	template <typename T> static T clamp(T value, T min, T max);
};

class tentrillion_vector {
  public:
	/**
	 * @brief Construct a new tentrillion vector object
	 *
	 * @param x_position The X-Coordinate of this Vector.
	 * @param y_position The Y-Coordinate of this Vector.
	 * @param z_position The Z-Coordinate of this Vector.
	 */
	tentrillion_vector(const float &x_position, const float &y_position,
					   const float &z_position);

	/**
	 * @brief The X-coordinate of this Vector.
	 *
	 */
	float x_position;
	/**
	 * @brief The Y-coordinate of this Vector.
	 *
	 */
	float y_position;
	/**
	 * @brief The Z-coordinate of this Vector.
	 *
	 */
	float z_position;

	/**
	 * @brief This normalizes the current Vector and returns the result.
	 *
	 * @return tentrillion_vector The normalized Vector, or a Unit Vector.
	 */
	[[nodiscard]] tentrillion_vector normalize() const;

	/**
	 * @brief Get the length of the specified Vector in use for normalization
	 * and other operations.
	 *
	 * @return float Length of this Vector.
	 */
	[[nodiscard]] float magnitude() const;

	/**
	 * @brief Returns the dot-product of two Vectors.
	 *
	 * @param other The other Vector.
	 * @return The dot product of the two Vectors.
	 */
	[[nodiscard]] float dot(const tentrillion_vector &other);

	/**
	 * @brief Returns the cross-product of two Vectors.
	 *
	 * @param other The other Vector.
	 * @return tentrillion_vector The cross product of the two Vectors.
	 */
	[[nodiscard]] tentrillion_vector cross(const tentrillion_vector &other) const;

	/**
	 * @brief Calculate the angle between two Vectors.
	 *
	 * @param other The other Vector.
	 * @return float The angle between the two Vectors by the dot and cross
	 * products.
	 */
	[[nodiscard]] float angle(const tentrillion_vector &other);

	/**
	 * @brief Addition with another Vector.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator+(const tentrillion_vector &lhs,
										const tentrillion_vector &rhs) {
		return {lhs.x_position + rhs.x_position,
				lhs.y_position + rhs.y_position,
				lhs.z_position + rhs.z_position};
	}

	/**
	 * @brief Subtraction with another Vector.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator-(const tentrillion_vector &lhs,
										const tentrillion_vector &rhs) {
		return {lhs.x_position - rhs.x_position,
				lhs.y_position - rhs.y_position,
				lhs.z_position - rhs.z_position};
	}

	/**
	 * @brief Division with another Vector.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator/(const tentrillion_vector &lhs,
										const tentrillion_vector &rhs) {
		return {lhs.x_position / rhs.x_position,
				lhs.y_position / rhs.y_position,
				lhs.z_position / rhs.z_position};
	}

	/**
	 * @brief Multiplication with another Vector.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator*(const tentrillion_vector &lhs,
										const tentrillion_vector &rhs) {
		return {lhs.x_position * rhs.x_position,
				lhs.y_position * rhs.y_position,
				lhs.z_position * rhs.z_position};
	}

	/**
	 * @brief Addition with a float.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator+(const tentrillion_vector &lhs,
										const float &rhs) {
		return {lhs.x_position + rhs, lhs.y_position + rhs,
				lhs.z_position + rhs};
	}

	/**
	 * @brief Subtraction with a float.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator-(const tentrillion_vector &lhs,
										const float &rhs) {
		return {lhs.x_position - rhs, lhs.y_position - rhs,
				lhs.z_position - rhs};
	}

	/**
	 * @brief Division with a float.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator/(const tentrillion_vector &lhs,
										const float &rhs) {
		return {lhs.x_position / rhs, lhs.y_position / rhs,
				lhs.z_position / rhs};
	}

	/**
	 * @brief Multiplication with a float.
	 * @param lhs Left-side operator.
	 * @param rhs Right-side operator.
	 */
	friend tentrillion_vector operator*(const tentrillion_vector &lhs,
										const float &rhs) {
		return {lhs.x_position * rhs, lhs.y_position * rhs,
				lhs.z_position * rhs};
	}
};

/**
 * @brief TenTrillion Quaternion Operations.
 *
 */
class tentrillion_quaternion {};

#endif