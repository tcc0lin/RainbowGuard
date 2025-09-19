package com.tcc0lin.rainbowguard;

import android.os.Bundle;
import android.util.Log;
import android.widget.TextView;

import androidx.appcompat.app.AppCompatActivity;

import com.tcc0lin.rainbowguard.databinding.ActivityMainBinding;

import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;

public class MainActivity extends AppCompatActivity {

    private static final String TAG = "MainActivity";
    private static String soFilePath = null;

    // Used to load the 'rainbowguard' library on application startup.
    static {
        System.loadLibrary("rainbowguard");
    }

    private ActivityMainBinding binding;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        binding = ActivityMainBinding.inflate(getLayoutInflater());
        setContentView(binding.getRoot());

        // 从 assets 复制 so 文件到外部存储
        soFilePath = copyAssetToExternalStorage("libprotectee.so");

        // Example of a call to a native method
        TextView tv = binding.sampleText;
        tv.setText(stringFromJNI());
    }

    /**
     * 从 assets 复制文件到外部存储目录
     * @param assetName assets 中的文件名
     * @return 复制后的文件路径
     */
    private String copyAssetToExternalStorage(String assetName) {
        File outputDir = new File(getExternalFilesDir(null), "libs");
        if (!outputDir.exists()) {
            outputDir.mkdirs();
        }

        File outputFile = new File(outputDir, assetName);

        // 如果文件已存在，先删除
        if (outputFile.exists()) {
            outputFile.delete();
        }

        try (InputStream in = getAssets().open(assetName);
             OutputStream out = new FileOutputStream(outputFile)) {

            byte[] buffer = new byte[1024];
            int read;
            while ((read = in.read(buffer)) != -1) {
                out.write(buffer, 0, read);
            }

            Log.i(TAG, "File copied to: " + outputFile.getAbsolutePath());
            return outputFile.getAbsolutePath();
        } catch (IOException e) {
            Log.e(TAG, "Failed to copy asset file: " + assetName, e);
            return null;
        }
    }

    /**
     * 获取 so 文件的路径
     * @return so 文件的路径
     */
    public static String getSoFilePath() {
        return soFilePath;
    }

    /**
     * A native method that is implemented by the 'rainbowguard' native library,
     * which is packaged with this application.
     */
    public native String stringFromJNI();
}