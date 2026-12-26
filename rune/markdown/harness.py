"""Assemble the same Markdown scanner for each native replay driver."""
from pathlib import Path

HERE = Path(__file__).parent

CHECK_TABLE = """
  proc check_table() {
    if md_kind == 5 {
      var i = 0;
      while i < md_count {
        if md_items[i].block == 9 { md_item_table(i); }
        i = i+1;
      }
    }
    if md_kind == 7 {
      if md_columns < 1 || md_row(md_start) <= md_start { fail("invalid table"); }
      if md_cell_stop[0] < md_cell_start[0] || md_align(0) > 2 { fail("invalid cell"); }
    }
    return 0;
  }
"""


def scanner(header, driver, *, stream=False):
    def parts(*names):
        return "".join((HERE / f"{name}.kn").read_text() for name in names)

    return (parts("close", "list_layout") + header
            + parts("storage", "list_storage", "quote_storage", "table_storage")
            + (parts("stream_storage") if stream else "")
            + parts("run", "display", "blocks", "html_tag", "html", "lists", "tables", "quotes", "rows", "document")
            + (parts("stream") if stream else "") + CHECK_TABLE + driver)
