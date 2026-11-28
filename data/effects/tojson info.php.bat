REM "c:\program files\php\php.exe" %0
"php" %0
pause
<?php

$data = file("effect_list.md");

$started = false;
$out = [];

foreach($data as $line)
{
    $line = trim($line);

    if(substr($line, 0, 3) == "--:")
        $started = true;
    else if($started)
    {
        $fields = explode("|", $line);

        for($i = 0; $i < count($fields); $i++)
            $fields[$i] = trim($fields[$i]);

        if(count($fields) != 3)
            continue;

        $id = (int)$fields[0];

        $out[$id] = [
            "id" => $fields[1]
        ];

        if($fields[2] != "")
            $out[$id]["desc"] = $fields[2];
    }
}

file_put_contents("effects.json", json_encode($out, JSON_PRETTY_PRINT | JSON_UNESCAPED_SLASHES));