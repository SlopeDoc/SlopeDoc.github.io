"""Replaces {{ slope_tag }} in the pages with the tag of slope's latest release."""

import json
import logging
import os
import urllib.request

# used when GitHub cannot be reached
FALLBACK = "v0.3.1"
URL = "https://api.github.com/repos/baptiste-genest/slope/releases/latest"

log = logging.getLogger("mkdocs.hooks.slope_tag")
_tag = FALLBACK


def on_config(config):
    global _tag
    request = urllib.request.Request(URL, headers={"Accept": "application/vnd.github+json"})
    # the CI token avoids the limit on anonymous requests
    if os.environ.get("GITHUB_TOKEN"):
        request.add_header("Authorization", "Bearer " + os.environ["GITHUB_TOKEN"])
    try:
        with urllib.request.urlopen(request, timeout=10) as r:
            _tag = json.load(r)["tag_name"]
    except Exception as e:
        log.warning("latest slope release not found (%s), using %s", e, FALLBACK)
        _tag = FALLBACK
    return config


def on_page_markdown(markdown, **kwargs):
    return markdown.replace("{{ slope_tag }}", _tag)
