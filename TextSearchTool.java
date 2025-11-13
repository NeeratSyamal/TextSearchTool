import java.io.*;
import java.util.*;
import java.util.logging.*;

public class TextSearchTool {
    private static final Logger logger = Logger.getLogger(TextSearchTool.class.getName());

    private Scanner scanner = new Scanner(System.in);
    private List<Criterion> criteria = new ArrayList<>();
    private String outputFormat = "count"; // count/show
    private FileNode root;

    public static void main(String[] args) {
        if (args.length < 1) {
            System.out.println("Usage: java TextSearchTool <directory>");
            System.exit(1);
        }

        File dir = new File(args[0]);
        if (!dir.isDirectory()) {
            System.out.println("Error: Not a directory: " + args[0]);
            System.exit(1);
        }

        TextSearchTool app = new TextSearchTool();
        try {
            app.root = app.buildFileTree(dir);
            logger.info("Project loaded. Root: " + dir.getName());
        } catch (IOException e) {
            logger.log(Level.SEVERE, "Error loading directory", e);
            System.exit(1);
        }

        app.runMenu();
    }

    // --- Menu ---
    private void runMenu() {
        boolean running = true;
        while (running) {
            System.out.println("\n--- Main Menu ---");
            System.out.println("1. Set Criteria (+/- t/r text)");
            System.out.println("2. Set Output Format (count/show)");
            System.out.println("3. Generate Report");
            System.out.println("4. Quit");
            System.out.print("Select option (1-4): ");
            String choice = scanner.nextLine().trim();

            switch (choice) {
                case "1" -> setCriteria();
                case "2" -> setOutputFormat();
                case "3" -> generateReport();
                case "4" -> {
                    logger.info("Exiting application.");
                    running = false;
                }
                default -> System.out.println("Invalid choice, please choose 1-4.");
            }
        }
    }

    // --- Build File Tree ---
    private FileNode buildFileTree(File file) throws IOException {
        FileNode node = new FileNode(file.getName(), file.isDirectory());
        if (file.isDirectory()) {
            File[] children = file.listFiles();
            if (children != null) {
                for (File f : children) node.children.add(buildFileTree(f));
            }
        } else {
            node.content = readFile(file);
        }
        return node;
    }

    private String readFile(File file) throws IOException {
        StringBuilder sb = new StringBuilder();
        try (BufferedReader br = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = br.readLine()) != null) sb.append(line).append("\n");
        }
        return sb.toString();
    }

    // --- Set Criteria ---
    private void setCriteria() {
    System.out.println("Enter criteria (blank line to finish):");
    System.out.println("Example formats:");
    System.out.println("  + r TODO  -> include lines matching regex 'TODO'");
    System.out.println("  - t fix   -> exclude lines containing 'fix'");

    List<Criterion> newCriteria = new ArrayList<>();
    while (true) {
        String line = scanner.nextLine().trim();
        if (line.isEmpty()) break;

        if (line.length() < 4 || !("+ -".contains(line.substring(0,1))) || !"tr".contains(line.substring(2,3))) {
            System.out.println("Invalid format. Try again using the examples above.");
            continue;
        }

        boolean include = line.charAt(0) == '+';
        boolean regex = line.charAt(2) == 'r';
        String text = line.substring(4).trim();
        if (text.isEmpty()) {
            System.out.println("Pattern cannot be empty.");
            continue;
        }

        newCriteria.add(new Criterion(include, regex, text));
    }
    if (newCriteria.isEmpty()) newCriteria.add(new Criterion(true, true, ".*")); // default
    this.criteria = newCriteria;
    logger.info("Saved " + criteria.size() + " criteria.");
}


    // --- Set Output Format ---
    private void setOutputFormat() {
        System.out.println("Choose output format:");
        System.out.println("1. Count of matching lines per file");
        System.out.println("2. Show actual matching lines");
        String choice = scanner.nextLine().trim();
        outputFormat = switch (choice) {
            case "1" -> "count";
            case "2" -> "show";
            default -> {
                System.out.println("Invalid choice, defaulting to count.");
                yield "count";
            }
        };
        logger.info("Output format set to: " + outputFormat);
    }

    // --- Generate Report ---
    private void generateReport() {
        System.out.println("Generating report...\n");
        if (outputFormat.equals("count")) printCount(root, 0);
        else printShow(root, 0);
        System.out.println("\nReport complete.");
    }

    private boolean isIncluded(String line) {
        for (Criterion c : criteria) if (!c.include && c.matches(line)) return false;
        for (Criterion c : criteria) if (c.include && c.matches(line)) return true;
        return false;
    }

    private int printCount(FileNode node, int indent) {
        String prefix = "  ".repeat(indent);
        if (node.isDirectory) {
            int sum = 0;
            for (FileNode child : node.children) sum += printCount(child, indent+1);
            System.out.println(prefix + node.name + ": " + sum + " lines");
            return sum;
        } else {
            int count = 0;
            for (String line : node.content.split("\n")) if (isIncluded(line)) count++;
            System.out.println(prefix + node.name + ": " + count + " lines");
            return count;
        }
    }

    private void printShow(FileNode node, int indent) {
        String prefix = "  ".repeat(indent);
        if (node.isDirectory) {
            System.out.println(prefix + node.name + ":");
            for (FileNode child : node.children) printShow(child, indent+1);
        } else {
            System.out.println(prefix + node.name + ":");
            int lineNum = 1;
            for (String line : node.content.split("\n")) {
                if (isIncluded(line)) System.out.println(prefix + "  " + lineNum + " " + line);
                lineNum++;
            }
        }
    }
}
