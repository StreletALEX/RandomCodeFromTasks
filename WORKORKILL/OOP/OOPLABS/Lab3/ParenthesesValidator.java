public class ParenthesesValidator {
    private static final Logger logger = new Logger("Parentheses", LogLevel.TRACE, new PatternFormatter(), new ConsoleSink());

    public static boolean isValid(String input) {
        int open = 0;          // how many "(" are still waiting for a ")"
        boolean valid = true;

        for (int i = 0; i < input.length(); i++) {
            char c = input.charAt(i);
            if (c == '(') {
                open++;
                logger.trace("Opening parenthesis found at position " + i);
            } else if (c == ')') {
                if (open > 0) {
                    open--; // this ")" closes one "("
                    logger.info("Matching pair found: '(' closed at position " + i);
                } else {
                    // a ")" with no "(" before it: invalid
                    logger.warn("Closing parenthesis at position " + i
                            + " has no opening parenthesis to match");
                    valid = false;
                    break;
                }
            }
        }

        // at the end, any "(" left open means invalid
        if (valid && open > 0) {
            logger.warn(open + " opening parenthesis(es) never closed");
            valid = false;
        }

        logger.info("Validation result for \"" + input + "\": " + valid);

        if (!valid) {
            logger.error("The string \"" + input + "\" is invalid: "
                    + "its parentheses are not correctly matched");
        }
        return valid;
    }
}
