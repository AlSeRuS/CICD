#!/bin/bash

if [[ "$CI_JOB_STATUS" == "failed" ]]; then 
    STATUS="ОШИБКА"
else
    STATUS="УСПЕХ"
fi
MESSAGE="$CI_JOB_STAGE: $CI_JOB_NAME - $STATUS"
TOKEN="7285950897:AAGghJ6b9sJDI4veC5yvO9WKhH4Kn9xuZoc"
URL="https://api.telegram.org/bot$TOKEN/sendMessage"
curl -X POST -H "Content-Type: application/json" -d "{\"chat_id\": \"-1002264689802\", \"text\": \"$MESSAGE\"}" $URL
