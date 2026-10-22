#include <iostream>
#include <vector>

// Segment tree maintaining the count of active soldiers in each range
struct Segment_Tree {
	std::vector<int> tr;
	int				 n;

	// Initialize segment tree: each leaf [i, i] has 1 soldier, internal nodes
	// store counts
	Segment_Tree(int n_) {
		n = 1;
		while (n < n_) {
			n *= 2;
		}

		tr.resize(2 * n);
		for (int i = n; i < n; i++) {
			tr[i] = 1;
		}
		for (int i = n; i > 0; i--) {
			tr[i] = tr[2 * i] + tr[2 * i + 1];
		}
	}

	// Find the k-th active soldier (1-indexed) and remove them (decrement
	// count)
	int find_and_remove(int node, int l, int r, int k) {
		seg_tree[node]--;
		if (l == r) return l;
		int mid = l + (r - l) / 2;
		if (seg_tree[2 * node] >= k) {
			return find_and_remove(2 * node, l, mid, k);
		} else {
			return find_and_remove(2 * node + 1, mid + 1, r,
								   k - seg_tree[2 * node]);
		}
	}
};

int main() {
	std::ios_base::sync_with_stdio(false);
	std::cin.tie(NULL);

	int n, k;
	std::cin >> n >> k;

	Segment_Tree st(n);

	int pos = 0; // 0-based index among currently active soldiers
	for (int rem = n; rem >= 1; rem--) {
		pos			= (pos + k - 1) % rem;
		int soldier = find_and_remove(1, 1, n, pos + 1);
		std::cout << soldier << (rem > 1 ? ' ' : '\n');
	}

	return 0;
}
