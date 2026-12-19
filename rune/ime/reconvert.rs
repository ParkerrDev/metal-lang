// Link with rune_edit from the selected Rune checkout.
use rune_edit::{Ime, TextEdit};
use std::io::{self, Read, Write};

fn read(input: &mut impl Read) -> io::Result<usize> {
    let mut raw = [0u8; 4];
    input.read_exact(&mut raw)?;
    usize::try_from(u32::from_le_bytes(raw)).map_err(|_| io::ErrorKind::InvalidData.into())
}

fn units(text: &str, end: usize) -> io::Result<usize> {
    let prefix = text.get(..end).ok_or(io::ErrorKind::InvalidData)?;
    Ok(prefix.encode_utf16().count())
}

fn record(e: &TextEdit, out: &mut impl Write) -> io::Result<()> {
    let Some(feed) = e.ime_text() else {
        return out.write_all(&[0; 32]);
    };
    let s = &feed.selection;
    let word = if s.is_empty() {
        feed.word_at(s.start)
    } else {
        s.clone()
    };
    let end = feed
        .start
        .checked_add(feed.text.len())
        .ok_or(io::ErrorKind::InvalidData)?;
    let x = units(&feed.text, word.start)?;
    let y = units(&feed.text, word.end)?;
    let length = y.checked_sub(x).ok_or(io::ErrorKind::InvalidData)?;
    for n in [
        1,
        feed.start,
        end,
        word.start,
        word.end,
        x,
        length,
        units(&feed.text, s.end)?,
    ] {
        let value = u32::try_from(n).map_err(|_| io::ErrorKind::InvalidData)?;
        out.write_all(&value.to_le_bytes())?;
    }
    Ok(())
}

fn main() -> io::Result<()> {
    let mut input = io::stdin().lock();
    let mut out = io::BufWriter::new(io::stdout().lock());
    for _ in 0..read(&mut input)?.min(65536) {
        let n = read(&mut input)?.min(131072);
        let a = read(&mut input)?;
        let b = read(&mut input)?;
        let secure = read(&mut input)?;
        let composing = read(&mut input)?;
        let mut raw = vec![0; n];
        input.read_exact(&mut raw)?;
        let text = String::from_utf8(raw).map_err(|_| io::ErrorKind::InvalidData)?;
        let mut e = TextEdit::new(text);
        let _ = e.ime(&Ime::Select(a..b));
        if secure != 0 {
            e.set_secure(true);
        }
        if composing != 0 {
            let _ = e.ime(&Ime::Preedit("x".into(), None, Vec::new()));
        }
        record(&e, &mut out)?;
    }
    out.flush()
}
