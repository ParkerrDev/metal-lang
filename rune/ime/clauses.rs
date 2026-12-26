// Standalone differential probe for the workspace Rune pin.
use rune_edit::{Clause, Ime, TextEdit};
use std::io::{self, Write};

fn record(edit: &TextEdit, out: &mut impl Write) -> io::Result<()> {
    let (a, b) = edit.preedit_target().unwrap_or_default();
    let parts = edit.preedit_clauses();
    for n in [a, b, parts.len()] {
        let word = u32::try_from(n).map_err(|_| io::ErrorKind::InvalidData)?;
        out.write_all(&word.to_le_bytes())?;
    }
    for part in parts.into_iter().take(3) {
        let range = part.range();
        for n in [range.start, range.end, usize::from(part.is_target())] {
            let word = u32::try_from(n).map_err(|_| io::ErrorKind::InvalidData)?;
            out.write_all(&word.to_le_bytes())?;
        }
    }
    Ok(())
}

fn main() -> io::Result<()> {
    let mut edit = TextEdit::new("");
    let mut out = io::BufWriter::new(io::stdout().lock());
    for x in 0..=10 {
        for y in 0..=10 {
            for target in [false, true] {
                let span = Clause::new(x..y);
                let middle = if target { span.target() } else { span };
                let parts = vec![Clause::new(0..1), middle, Clause::new(4..8).target()];
                for a in 0..=10 {
                    for b in 0..=10 {
                        let event = Ime::Preedit("a日🙂x".into(), Some((a, b)), parts.clone());
                        let _ = edit.ime(&event);
                        record(&edit, &mut out)?;
                    }
                }
            }
        }
    }
    out.flush()
}
