import java.util.ArrayList;
import java.util.List;

public class FileNode {
    String name;
    boolean isDirectory;
    List<FileNode> children = new ArrayList<>();
    String content; // only for files

    public FileNode(String name, boolean isDirectory) {
        this.name = name;
        this.isDirectory = isDirectory;
    }
}
