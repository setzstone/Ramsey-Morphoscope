#!/bin/sh
# sh replay.sh 744    or    sh replay.sh 888    or    sh replay.sh 710
# Compiles the programs, replays that result from its config and compares it with the answer file one folder up. Ends with SAME ANSWER.
set -e
case "$1" in 744) ;; 710) r=6_6;; 888) r=5_7;; *) echo "sh replay.sh 744   or   sh replay.sh 888   or   sh replay.sh 710"; exit 1;; esac
if [ "$1" = 744 ]; then
  value() { awk -v k="$1" '$1==k{sub(/^[a-z]+ /,"");print}' ../configs/744-points.txt; }
  cd bloom-rush; [ -x rush ] || sh build.sh
  q=$(value puzzle); s=$(value start); b=$(value bloom); p=$(value split); dials=$(value rush); keep=${b##* }; b=${b% *}; flip=${p% *}; spare=${p#* }
  [ -f wide_${q}_pgl.bin ] || ./build $q pgl
  [ -f wide_$q.bin ] || ./build $q
  rm -f near-misses.txt parts.txt rush_answer_*.txt
  ./bloom $q 3600 $s $flip $b 1 1 $keep          # one start, up to the flip at which the near miss was met
  ./split $q near-misses.txt $s $flip $spare parts.txt
  ./rush $q near-misses.txt $s $flip parts.txt 40000000 $dials
  cmp rush_answer_744.txt ../../answer_744.txt
  echo SAME ANSWER; exit
fi
[ -x morphoscope ] || sh build.sh
./morphoscope replay configs/$1-points.txt
cmp answer_${r}_$1.txt ../answer_$1.txt
echo SAME ANSWER
