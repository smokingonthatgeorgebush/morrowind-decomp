#!/usr/bin/env python3
"""Put a claim issue on the Claims project board (run from the claims-board
workflow). Needs a token with the `project` scope in the CLAIMS_TOKEN
secret; without it, this exits 0 and the maintainer can enable the
board's built-in "Auto-add to project" workflow instead."""
import json
import os
import re
import sys
import urllib.request

PROJECT_ID = "PVT_kwHOFX1uf84BuM6B"
CLAIM_TYPE_FIELD = "PVTSSF_lAHOFX1uf84BuM6BzhsSg6A"
REGION_FIELD = "PVTSSF_lAHOFX1uf84BuM6BzhsSg6E"

# Mirrors tools/next_targets.py (keep in sync).
REGIONS = [
    ("game code",           0x00401000, 0x00679000),
    ("zlib",                0x00679000, 0x00694000),
    ("library",             0x00694000, 0x006A2000),
    ("CRT / thunks",        0x006A2000, 0x00737000),
    ("TAKEOUT_",            0x00737000, 0x00740000),
]


def region_of(address: int) -> str:
    for name, lo, hi in REGIONS:
        if lo <= address < hi:
            return name
    return ""


def gql(token: str, query: str, variables: dict) -> dict:
    req = urllib.request.Request(
        "https://api.github.com/graphql",
        data=json.dumps({"query": query, "variables": variables}).encode(),
        headers={"Authorization": f"bearer {token}", "Content-Type": "application/json"})
    with urllib.request.urlopen(req, timeout=30) as r:
        return json.load(r)


def main() -> None:
    token = os.environ.get("CLAIMS_TOKEN", "")
    body = os.environ.get("ISSUE_BODY", "")
    node_id = os.environ.get("ISSUE_NODE_ID", "")
    # The workflow passes the body through toJSON(), so it arrives as a
    # JSON string (quoted, newlines escaped). Decode it back.
    if body.startswith('"'):
        try:
            body = json.loads(body)
        except ValueError:
            pass
    if not token or not node_id:
        print("CLAIMS_TOKEN secret not set: skipping board automation "
              "(enable the board's built-in auto-add workflow instead)")
        return

    target = ""
    m = re.search(r"### Target\s+(.+)", body or "")
    if m:
        target = m.group(1).strip().splitlines()[0]

    claim_type = "function"
    if target.startswith("src/") or target.endswith((".cpp", ".h")):
        claim_type = "file"
    elif re.fullmatch(r"0x[0-9a-fA-F]{8}", target):
        claim_type = "function"

    region = ""
    m = re.search(r"0x([0-9a-fA-F]{8})", target)
    if m:
        region = region_of(int(m.group(1), 16))

    added = gql(token, "mutation($project: ID!, $content: ID!) {"
                       "  addProjectV2ItemById(input: {projectId: $project, contentId: $content})"
                       "  { item { id } } }",
                {"project": PROJECT_ID, "content": node_id})
    item = added["data"]["addProjectV2ItemById"]["item"]["id"]
    print(f"added issue to Claims board: {item}")

    fields = gql(token, "query($project: ID!) { node(id: $project) {"
                        "  ... on ProjectV2 { fields(first: 50) { nodes {"
                        "    ... on ProjectV2SingleSelectField { id name options { id name } }"
                        "  } } } } }", {"project": PROJECT_ID})
    field_meta = {f["id"]: {o["name"]: o["id"] for o in f.get("options", [])}
                  for f in fields["data"]["node"]["fields"]["nodes"]
                  if f.get("id") and f.get("options")}

    for field_name, value in (("Claim type", claim_type), ("Region", region)):
        if not value:
            continue
        for fid, options in field_meta.items():
            if value in options:
                gql(token, "mutation($project: ID!, $item: ID!, $field: ID!, $value: String!) {"
                           "  updateProjectV2ItemFieldValue(input: {projectId: $project,"
                           "    itemId: $item, fieldId: $field, value: {"
                           "    singleSelectOptionId: $value}}) { clientMutationId } }",
                    {"project": PROJECT_ID, "item": item, "field": fid, "value": options[value]})
                print(f"set {field_name} = {value}")
                break


if __name__ == "__main__":
    main()
