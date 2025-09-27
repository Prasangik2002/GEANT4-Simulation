#!/bin/bash

BATCH_SIZE=100000000
TOTAL_EVENTS=1000000000
RUNS=$((TOTAL_EVENTS / BATCH_SIZE))
MAX_PARALLEL=6

for ((i=1; i<=RUNS; i++))
do
  echo "Starting batch $i with $BATCH_SIZE events"
  ./Neutronsource < /home/prasangik/GEANT_4_10/kaushik/run1.mac  &
  # Limit parallel jobs
  if (( i % MAX_PARALLEL == 0 )); then
    wait
  fi
done

wait

