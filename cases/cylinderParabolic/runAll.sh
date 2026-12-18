#!/bin/bash
# Run multiple simulations in subfolders sharing constant/ and system/


runs=("0_20" "0_100" "0_200" "0_500" "0_800")

for r in "${runs[@]}"; do
    echo "=== Starting $r ==="
    r_case="case_${r}"           # subfolder name for run results
    mkdir -p "$r_case"
    ln -sf ../constant "$r_case/constant"
    ln -sf ../system "$r_case/system"
    cp -r "$r" "$r_case/0"
    cd "$r_case" || exit
    icoFoam > log.$r 2>&1
    paraFoam -touch
    cd ..
    echo "=== Finished $r ==="
done

