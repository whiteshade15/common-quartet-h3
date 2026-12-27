# Three phylogenetic trees with no common quartet: h(3) = 14

Let h(3) be the least n such that any three unrooted binary phylogenetic trees on the same n taxa share a quartet: four taxa a, b, c, d that all three trees split in the same way, ab|cd. Snir and Yuster ([arXiv:2602.23096](https://arxiv.org/abs/2602.23096)) ask for h(k) in general and show 11 ≤ h(3) ≤ 14.

**Result: h(3) = 14.** Three trees on 13 taxa can avoid a common quartet. Three trees on 14 taxa cannot.

## Lower bound

These three trees on 13 taxa (also in `example13.txt`) have no common quartet:

```
(1,(((((2,3),4),(((5,10),7),(9,13))),(6,(11,12))),8));
(1,(((((2,(6,7)),((3,(8,10)),(12,13))),(9,11)),4),5));
(1,((((((2,(5,8)),(11,13)),(4,(6,10))),(9,12)),3),7));
```

`python3 verify.py example13.txt` checks this directly.

## Upper bound

It follows from the theorem of Snir and Yuster that g(3,n) ≥ 2n/27, taken at n = 14. Here is a separate short argument for n = 14.

1. In each of the first two trees take a vertex whose three branches each hold at most 7 taxa. This sorts the 14 taxa into a 3 × 3 table.
2. For every such table, one edge at each of these two vertices gives sets X and Y, separated in both trees, with |X|, |Y| ≥ 3 and |X| + |Y| ≥ 7. `upper14.py` checks all 97,614 tables.
3. The third tree, restricted to X ∪ Y, has an edge with at least 3 taxa on each side. Some side S holds at least 2 taxa of X. If the other side holds 2 of Y, we have a common quartet. If not, S holds at least 2 of Y, and the other side, which has at least 3 taxa and at most 1 of Y, holds at least 2 of X. This is again a common quartet.

## Complete enumeration

Removing a taxon from a triple with no common quartet leaves such a triple. `enum.cpp` therefore grows all triples one taxon at a time and keeps one per class, up to renaming taxa and reordering the trees.

| taxa | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| classes | 1 | 2 | 7 | 95 | 1587 | 19717 | 98829 | 158310 | 91114 | 10516 | 97 | 0 |

All 97 classes on 13 taxa are in `triples13.txt`. Separate programs confirm the counts of labelled triples up to 8 taxa. The class counts from 9 taxa on rest on `enum.cpp` alone. The value of h(3) does not depend on them.

## Run everything

`sh run.sh` needs Python 3 and g++. It takes about a minute of CPU time and is deterministic.

## Limits

We found no earlier determination of h(3), but we read only the arXiv version of Snir and Yuster, not the journal version ([doi:10.1016/j.dam.2026.02.042](https://doi.org/10.1016/j.dam.2026.02.042)). A related paper, [arXiv:2607.12778](https://arxiv.org/abs/2607.12778), states 10 ≤ h(3) ≤ 14.

The question was listed as an open problem in the [Left to Solve biology repository](https://github.com/lefttosolve-bio/left-to-solve-biology/pull/1). The work was done with the help of Claude (Anthropic).

Author: Cyrus White (whiteshade15)
