#!/usr/bin/env bash
# Test the C++ solutions, build the site and push it to the devdoq server.
# Usage: ./scripts/deploy.sh
set -euo pipefail
cd "$(dirname "$0")/.."

HOST="${DEPLOY_HOST:-devdoq}"

./tests/run.sh
pnpm build
rsync -az --delete dist/ "$HOST:/var/www/dsa/"

echo "Deployed to $HOST"
