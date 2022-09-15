for /l %%n in (50, 25, 200) do python exp_accuracy.py --n %%n --poly random
for /l %%n in (50, 25, 200) do python exp_accuracy.py --n %%n --poly lab
for /l %%n in (50, 25, 200) do python exp_accuracy.py --n %%n --poly floor-plan