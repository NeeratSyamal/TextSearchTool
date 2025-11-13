import java.util.logging.*;
import java.util.regex.Pattern;
import java.util.regex.PatternSyntaxException;

// Strategy interface
interface MatchStrategy {
    boolean matches(String line);
}

// Regex strategy
class RegexMatch implements MatchStrategy {
    private Pattern pattern;

    public RegexMatch(String regex) {
        pattern = Pattern.compile(regex);
    }

    @Override
    public boolean matches(String line) {
        return pattern.matcher(line).find();
    }
}

// Plain text strategy
class TextMatch implements MatchStrategy {
    private String text;

    public TextMatch(String text) {
        this.text = text;
    }

    @Override
    public boolean matches(String line) {
        return line.contains(text);
    }
}

// Criterion
public class Criterion {
    boolean include; // + / -
    MatchStrategy strategy;
    private static final Logger logger = Logger.getLogger(Criterion.class.getName());

    public Criterion(boolean include, boolean regex, String text) {
        this.include = include;
        if (regex) {
            try {
                this.strategy = new RegexMatch(text);
            } catch (PatternSyntaxException e) {
                logger.warning("Invalid regex '" + text + "', using plain text instead.");
                this.strategy = new TextMatch(text);
            }
        } else {
            this.strategy = new TextMatch(text);
        }
    }

    public boolean matches(String line) {
        return strategy.matches(line);
    }
}
