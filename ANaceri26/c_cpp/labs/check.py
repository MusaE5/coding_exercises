from pathlib import Path
import os, shutil, subprocess, sys, tempfile
root = Path(__file__).resolve().parent
if os.name == 'nt':
    os.environ["PATH"] += os.pathsep + r"C:\msys64\ucrt64\bin;C:\iverilog\bin"
def run(*args):
    subprocess.run(args, check=True, timeout=45)
def main():
    if len(sys.argv)==1:
        for tool in ('gcc','iverilog','vvp'):
            print(tool,shutil.which(tool) or 'missing')
        print('Read lab1/SPEC.txt, edit answer.c, then run python check.py 1')
        return
    if len(sys.argv)!=2 or sys.argv[1] not in ('1','2','3','4'):
        sys.exit('Choose one lab, e.g. python check.py 1')
    n=int(sys.argv[1])
    os.chdir(root/('lab1','lab2','lab3','lab4')[n-1])
    with tempfile.TemporaryDirectory(dir=Path.cwd()) as tmp:
        out=str(Path(tmp)/('lab.exe' if n<3 else 'lab.vvp'))
        if n<3:
            run('gcc','-std=c17','-Wall','-Wextra','-pedantic','-g','test.c','answer.c','-o',out)
            run(out)
        else:
            env=os.environ.copy()
            env.update(TMP=tmp,TEMP=tmp,TMPDIR=tmp)
            compile_result=subprocess.run(['iverilog','-g2012','-Wall','-s','test','-o',out,'answer.sv','test.sv'],env=env,timeout=45)
            if (os.name=='nt' and compile_result.returncode in (-1073741819,3221225477)
                    and Path(out).is_file() and Path(out).read_bytes().startswith(b'#!')):
                print('Warning: Icarus exited abnormally on Windows after writing the simulation. Checking the new file with vvp.',flush=True)
            else:
                compile_result.check_returncode()
            result=subprocess.run(['vvp',out],stdout=subprocess.PIPE,text=True,timeout=20)
            print(result.stdout,end='')
            result.check_returncode()
            expected={3:'PASS 256 routing patterns',4:'PASS 2048 FIFO cycles'}
            if expected[n] not in result.stdout.splitlines():
                sys.exit('Simulation incomplete. No result from the checker.')
try:
    main()
except subprocess.CalledProcessError:
    sys.exit('Check failed. Read the first diagnostic above.')
except (OSError,subprocess.TimeoutExpired) as exc:
    sys.exit(str(exc))
