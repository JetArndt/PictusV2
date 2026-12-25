#include "matrix.h"
#include "rust_orz.h"

namespace Hw3D
{
	using Geom::RectFloat;

	Matrix OrthographicProjection(RectFloat zoomedArea)
	{
		Matrix proj;
		pictus_matrix_orthographic(
			zoomedArea.Left(),
			zoomedArea.Top(),
			zoomedArea.Right(),
			zoomedArea.Bottom(),
			&proj.m[0][0]);
		return proj;
	}

	Matrix Rotate(const float angle)
	{
		Matrix rot;
		pictus_matrix_rotate(angle, &rot.m[0][0]);
		return rot;
	}

	Matrix Scale(const float x, const float y, const float z)
	{
		Matrix scale;
		pictus_matrix_scale(x, y, z, &scale.m[0][0]);
		return scale;
	}

	Matrix Translate(float x, float y, float z)
	{
		Matrix out;
		pictus_matrix_translate(x, y, z, &out.m[0][0]);
		return out;
	}

	Matrix Identity()
	{
		Matrix out;
		pictus_matrix_identity(&out.m[0][0]);
		return out;
	}
}

Hw3D::Matrix operator*(const Hw3D::Matrix& lhs, const Hw3D::Matrix& rhs) {
	Hw3D::Matrix out;
	pictus_matrix_multiply(&lhs.m[0][0], &rhs.m[0][0], &out.m[0][0]);
	return out;
}
