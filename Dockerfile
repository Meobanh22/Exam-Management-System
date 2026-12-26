FROM python:3.12-slim

ENV PYTHONDONTWRITEBYTECODE=1 \
    PYTHONUNBUFFERED=1 \
    TERM=xterm-256color

WORKDIR /app

RUN apt-get update && apt-get install -y --no-install-recommends \
        g++ \
    && rm -rf /var/lib/apt/lists/*

RUN pip install --no-cache-dir pybind11 rich questionary

COPY build.sh bindings.cpp ./
COPY include/ ./include/
COPY ds/ ./ds/
COPY modules/ ./modules/
COPY python/ ./python/

RUN chmod +x build.sh && ./build.sh

CMD ["python3", "python/main.py"]
