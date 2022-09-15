for n in 50 75 100 125 150 175 200
do
    python3 exp_accuracy.py --n $n --poly random
    python3 exp_accuracy.py --n $n --poly lab
    python3 exp_accuracy.py --n $n --poly floor-plan
done