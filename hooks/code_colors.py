"""Syntax colors for the inline code."""

import html
import re

from pygments import highlight
from pygments.formatters import HtmlFormatter
from pygments.lexers import get_lexer_by_name

INLINE = re.compile(r"(<pre>(?:<span></span>)?)?<code>([^<]+)</code>")
CALL = re.compile(r'<span class="(?:n|nb)">(\w+)</span>(?=<span class="p">\()')
SCOPE = re.compile(r'<span class="n">(\w+)</span>(?=<span class="o">::)')
YAML = re.compile(r"(- )?[A-Za-z_]\w*:( .+)?")
CPP = re.compile(r"\w\(|::|->")


def language(code):
    if YAML.fullmatch(code):
        return "yaml"
    if CPP.search(code):
        return "c++"
    return None


def color_inline(match):
    if match[1]:  # a block without a language
        return match[0]
    code = html.unescape(match[2]).strip()
    lang = "c++" if code.startswith("c++ ") else language(code)
    if not lang:
        return match[0]
    code = code.removeprefix("c++ ")
    lexer = get_lexer_by_name(lang, stripnl=False, ensurenl=False)
    colored = highlight(code, lexer, HtmlFormatter(nowrap=True)).rstrip("\n")
    colored = SCOPE.sub(r'<span class="nc">\1</span>', colored)
    colored = CALL.sub(r'<span class="nf">\1</span>', colored)
    return f'<code class="highlight">{colored}</code>'


def on_page_content(content, **kwargs):
    return INLINE.sub(color_inline, content)
