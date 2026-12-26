use rune_edit::TextEdit;
use std::io::{self, Write};

fn main() -> io::Result<()> {
    let mut out = io::BufWriter::new(io::stdout().lock());
    for label in ["@x-agent", "雪é", "δοκιμή", "a", "🙂 hello"] {
        let mut edit = TextEdit::new("a  b").rich();
        edit.set_caret(2);
        edit.insert_pill("ref", label);
        let text = edit.text.clone();
        let n = text.len();
        let Some((range, _)) = edit.pills().next() else {
            return Err(io::ErrorKind::InvalidData.into());
        };
        for e in (0..=n).filter(|i| text.is_char_boundary(*i)) {
            for o in (0..=n).filter(|i| text.is_char_boundary(*i)) {
                edit.anchor = e;
                edit.focus = o;
                edit.snap_to_pills();
                writeln!(
                    out,
                    "{n} {e} {o} {} {} 0 {}",
                    range.start, range.end, edit.anchor
                )?;
            }
        }
    }
    out.flush()
}
