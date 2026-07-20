#!/bin/bash

SOURCE_DIR="submissions"
BACKUP_DIR="backup"
REPORT="report.txt"
ERROR_LOG="errors.log"

processed=0
duplicates=0
backedup=0

> "$REPORT"
> "$ERROR_LOG"

mkdir -p "$BACKUP_DIR" 2>>"$ERROR_LOG"

declare -A seen

for file in "$SOURCE_DIR"/*; do
    if [ -f "$file" ]; then
        ((processed++))

        checksum=$(md5sum "$file" | awk '{print $1}')

        if [[ -n "${seen[$checksum]}" ]]; then
            ((duplicates++))
            echo "$(basename "$file") is a duplicate of ${seen[$checksum]}" >> "$REPORT"
        else
            seen[$checksum]=$(basename "$file")
            cp "$file" "$BACKUP_DIR"/ 2>>"$ERROR_LOG"
            ((backedup++))
        fi
    fi
done

echo "" >> "$REPORT"
echo "Total files processed : $processed" >> "$REPORT"
echo "Duplicate files       : $duplicates" >> "$REPORT"
echo "Files backed up       : $backedup" >> "$REPORT"

echo "Processing complete."
echo "See report.txt and errors.log"
