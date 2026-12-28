#!/bin/sh
# sh replay.sh 740    or    sh replay.sh 888    or    sh replay.sh 710
# Compiles the programs, replays that result from its config and compares it with the answer file one folder up. Ends with SAME ANSWER.
set -e
case "$1" in 740) ;; 710) r=6_6;; 888) r=5_7;; *) echo "sh replay.sh 740   or   sh replay.sh 888   or   sh replay.sh 710"; exit 1;; esac
if [ "$1" = 740 ]; then
  value() { awk -v k="$1" '$1==k{sub(/^[a-z]+ /,"");print}' ../configs/740-points.txt; }
  cd bloom-mend; [ -x mend ] || sh build.sh
  q=$(value puzzle); s=$(value start); b=$(value bloom); m=$(value mend); keep=${b##* }; b=${b% *}; flip=${m%% *}; m=${m#* }; parts=${m%% *}; dials=${m#* }
  [ -f wide_${q}_pgl.bin ] || ./build $q pgl
  [ -f wide_$q.bin ] || ./build $q
  rm -f near-misses.txt mend_answer_*.txt
  ./bloom $q 3600 $s $flip $b 1 1 $keep          # one start, up to the flip at which the near miss was met
  ./mend $q near-misses.txt $s $flip $parts 2000000 $dials
  cmp mend_answer_740.txt ../../answer_740.txt
  echo SAME ANSWER; exit
fi
[ -x morphoscope ] || sh build.sh
./morphoscope replay configs/$1-points.txt
cmp answer_${r}_$1.txt ../answer_$1.txt
echo SAME ANSWER
