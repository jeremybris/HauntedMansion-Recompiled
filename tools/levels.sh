#!/bin/bash
# Starts in each of the given rooms, a few at a time, and pictures them at 16 and 20 s.
# usage: tools/levels.sh <lanes> <level> [level ...] ; needs a finished build. analysis/lv-<level>.png and .log
cd "$(dirname "$0")/.." || exit 1
mkdir -p analysis
lanes=$1; shift; all=("$@")
for ((l = 0; l < lanes; l++)); do
  ( for ((i = l; i < ${#all[@]}; i += lanes)); do
      NOBUILD=1 SLOT=$((l + 2)) LINES_OUT=1 timeout 60 bash tools/test.sh "lv-${all[i]}" 16,20 "${all[i]}" > "analysis/lv-${all[i]}.txt" 2>&1
    done ) &
done
wait
for v in "${all[@]}"; do
  echo "$v: $([ -f "analysis/lv-$v-20.png" ] && echo pictured || echo NO PICTURE), $(grep -c 'access violation\|fatal\|\[dump\]\|trap' "analysis/lv-$v.log") faults"
done
