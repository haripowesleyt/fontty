# fontty

A linux tool to change terminal font color and style using ANSI escape sequences.

## Features

- Supports **[140+ HTML color names](https://htmlcolorcodes.com/color-names/)** e.g., `red`, `blue`, `green`, etc.
- Supports RGB color values in the form `rrr,ggg,bbb`
- Supports HEX color codes in the form `rrggbb` or `rgb`
- Supports multiple font styles: `bold`, `italic`, `underline`, `strike`, `overline`

## Installation

```bash
git clone https://github.com/haripowesleyt/fontty.git
cd fontty
sudo make install PREFIX=/usr/local
```

## Usage

| Option          | Description                       |
|-----------------|-----------------------------------|
| -c, --`color`   | font color                        |
| -s, --`style`   | font style                        |
| -p, --`print`   | print value                 |
| -q, --`quiet`   | supress warnings  |
| -r, --`reset`   | reset defaults |
| -h, --`help`    | display help info          |
| -V, --`version` | output version info        |

### Examples
```bash
fontty -c red     # set font color using color name
fontty -c f00     # set font color using hex codes (short)
fontty -c ff0000  # set font color using hex codes (long)
fontty -c 255,0,0 # set font color using rgb values

fontty -s bold        # set single font style
fontty -s bold+italic # set multiple font styles

fontty -c red -s bold # set font color and style(s)

fontty -r # reset color and style to terminal's defaults

fontty -p 'Hello, world!' -c red -s bold  # print styled text
fontty -np 'Hello, world!' -c red -s bold # add newline after print
fontty -rp 'Hello, world' -c red -s bold  # reset after print
fontty -rnp 'Hello, world' -c red -s bold # reset and add newline after print
```

## License
This project is licensed under the **MIT License** – see the [LICENSE](https://raw.githubusercontent.com/haripowesleyt/fontty/main/LICENSE) file for details.
