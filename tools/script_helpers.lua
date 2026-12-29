-- Most scripts contain copies of the same helper functions. Their names were not in the ROM, so tools/decompile_scripts.py
-- takes the names of the functions and arguments from here. We chose them after what the code does.
--
-- A function gets the name if its code is the same, apart from the names of variables. The table that the functions of a
-- script share is called vars here, and keeps its number in the scripts. Similar functions with small differences have the
-- same name.

function GetMidpoint(unit1, unit2)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.ra = (vars.a + vars.aa) / 2
  vars.rb = (vars.b + vars.bb) / 2
  vars.rc = (vars.c + vars.cc) / 2
  return vars.ra, vars.rb, vars.rc
end

function GetMidpoint(unit1, unit2)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.a = (vars.a + vars.aa) / 2
  vars.b = (vars.b + vars.bb) / 2
  vars.c = (vars.c + vars.cc) / 2
  return vars.a, vars.b, vars.c
end

function JumpUnit(unit, height)
  vars.t = {
    0.1,
    0.09,
    0.08,
    0.07,
    0.06,
    0.05,
    0.04,
    0.03,
    0.02,
    0.01,
    0,
    -0.01,
    -0.02,
    -0.03,
    -0.04,
    -0.05,
    -0.06,
    -0.07,
    -0.08,
    -0.09,
    -0.1
  }
  vars.cnt = 1
  vars.py = 0
  vars.jx, vars.jy, vars.jz = GetUnitOffset(unit)
  while vars.cnt < 22 do
    vars.py = vars.py + vars.t[vars.cnt] * 0.5 * height
    SetUnitOffset(unit, vars.jx, vars.jy + vars.py, vars.jz)
    vars.cnt = vars.cnt + 1
    WaitFrame(1)
  end
end

function JumpUnit(unit, height)
  vars.t = {
    0.1,
    0.09,
    0.08,
    0.07,
    0.06,
    0.05,
    0.04,
    0.03,
    0.02,
    0.01,
    0,
    -0.01,
    -0.02,
    -0.03,
    -0.04,
    -0.05,
    -0.06,
    -0.07,
    -0.08,
    -0.09,
    -0.1
  }
  vars.cnt = 1
  vars.py = 0
  vars.jLC.x, vars.jy, vars.jz = GetUnitOffset(unit)
  while vars.cnt < 22 do
    vars.py = vars.py + vars.t[vars.cnt] * 0.5 * height
    SetUnitOffset(unit, vars.jLC.x, vars.jy + vars.py, vars.jz)
    vars.cnt = vars.cnt + 1
    WaitFrame(1)
  end
end

function JumpUnit(unit, height)
  vars.t = {
    0.1,
    0.09,
    0.08,
    0.07,
    0.06,
    0.05,
    0.04,
    0.03,
    0.02,
    0.01,
    0,
    -0.01,
    -0.02,
    -0.03,
    -0.04,
    -0.05,
    -0.06,
    -0.07,
    -0.08,
    -0.09,
    -0.1
  }
  vars.cnt = 1
  vars.py = 0
  vars.x, vars.y, vars.z = GetUnitOffset(unit)
  while vars.cnt < 22 do
    vars.py = vars.py + vars.t[vars.cnt] * 0.5 * height
    SetUnitOffset(unit, vars.x, vars.y + vars.py, vars.z)
    vars.cnt = vars.cnt + 1
    WaitFrame(1)
  end
end

function JumpUnits(unit1, unit2, height)
  vars.t = {
    0.1,
    0.09,
    0.08,
    0.07,
    0.06,
    0.05,
    0.04,
    0.03,
    0.02,
    0.01,
    0,
    -0.01,
    -0.02,
    -0.03,
    -0.04,
    -0.05,
    -0.06,
    -0.07,
    -0.08,
    -0.09,
    -0.1
  }
  vars.cnt = 1
  vars.py = 0
  vars.jx, vars.jy, vars.jz = GetUnitOffset(unit1)
  vars.jx2, vars.jy2, vars.jz2 = GetUnitOffset(unit2)
  while vars.cnt < 22 do
    vars.py = vars.py + vars.t[vars.cnt] * 0.5 * height
    SetUnitOffset(unit1, vars.jx, vars.jy + vars.py, vars.jz)
    SetUnitOffset(unit2, vars.jx2, vars.jy2 + vars.py, vars.jz2)
    vars.cnt = vars.cnt + 1
    WaitFrame(1)
  end
end

function MoveCameraBetween(unit1, unit2, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.ra = (vars.a + vars.aa) / 2
  vars.rb = (vars.b + vars.bb) / 2
  vars.rc = (vars.c + vars.cc) / 2
  MoveCamera(duration, vars.ra, vars.rb, vars.rc + -0.25)
end

function MoveCameraBetween(unit1, unit2, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.a = (vars.a + vars.aa) / 2
  vars.b = (vars.b + vars.bb) / 2
  vars.c = (vars.c + vars.cc) / 2
  MoveCamera(duration, vars.a, vars.b, vars.c + -0.25)
end

function MoveCameraBetween(unit1, unit2, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.ra = (vars.a + vars.aa) / 2
  vars.rb = (vars.b + vars.bb) / 2
  vars.rc = (vars.c + vars.cc) / 2
  MoveCamera(duration, vars.ra, vars.rb, vars.rc - 0.1 + -0.25)
end

function MoveCameraBetween(unit1, unit2, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.a = (vars.a + vars.aa) / 2
  vars.b = (vars.b + vars.bb) / 2
  vars.c = (vars.c + vars.cc) / 2
  MoveCamera(duration, vars.a, vars.b + 0.02, vars.c + -0.25)
end

function MoveCameraBetween3(unit1, unit2, unit3, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.aaa, vars.bbb, vars.ccc = GetUnitPos(unit3)
  if vars.a > vars.aa then
    if vars.a > vars.aaa then
      vars.ax1 = vars.a
    else
      vars.ax1 = vars.aaa
    end
  elseif vars.aaa > vars.aa then
    vars.ax1 = vars.aaa
  else
    vars.ax1 = vars.aa
  end
  if vars.a < vars.aa then
    if vars.a < vars.aaa then
      vars.ax2 = vars.a
    else
      vars.ax2 = vars.aaa
    end
  elseif vars.aaa < vars.aa then
    vars.ax2 = vars.aaa
  else
    vars.ax2 = vars.aa
  end
  if vars.b > vars.bb then
    if vars.b > vars.bbb then
      vars.by1 = vars.b
    else
      vars.by1 = vars.bbb
    end
  elseif vars.bbb > vars.bb then
    vars.by1 = vars.bbb
  else
    vars.by1 = vars.bb
  end
  if vars.b < vars.bb then
    if vars.b < vars.bbb then
      vars.by2 = vars.b
    else
      vars.by2 = vars.bbb
    end
  elseif vars.bbb < vars.bb then
    vars.by2 = vars.bbb
  else
    vars.by2 = vars.bb
  end
  if vars.c > vars.cc then
    if vars.c > vars.ccc then
      vars.cz1 = vars.c
    else
      vars.cz1 = vars.ccc
    end
  elseif vars.ccc > vars.cc then
    vars.cz1 = vars.ccc
  else
    vars.cz1 = vars.cc
  end
  if vars.c < vars.cc then
    if vars.c < vars.ccc then
      vars.cz2 = vars.c
    else
      vars.cz2 = vars.ccc
    end
  elseif vars.ccc < vars.cc then
    vars.cz2 = vars.ccc
  else
    vars.cz2 = vars.cc
  end
  vars.a = (vars.ax1 + vars.ax2) / 2
  vars.b = (vars.by1 + vars.by2) / 2
  vars.c = (vars.cz1 + vars.cz2) / 2
  MoveCamera(duration, vars.a, vars.b, vars.c + -0.25)
end

function MoveCameraBetween3(unit1, unit2, unit3, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.aaa, vars.bbb, vars.ccc = GetUnitPos(unit3)
  if vars.a > vars.aa then
    if vars.a > vars.aaa then
      vars.ax1 = vars.a
    else
      vars.ax1 = vars.aaa
    end
  elseif vars.aaa > vars.aa then
    vars.ax1 = vars.aaa
  else
    vars.ax1 = vars.aa
  end
  if vars.a < vars.aa then
    if vars.a < vars.aaa then
      vars.ax2 = vars.a
    else
      vars.ax2 = vars.aaa
    end
  elseif vars.aaa < vars.aa then
    vars.ax2 = vars.aaa
  else
    vars.ax2 = vars.aa
  end
  if vars.b > vars.bb then
    if vars.b > vars.bbb then
      vars.by1 = vars.b
    else
      vars.by1 = vars.bbb
    end
  elseif vars.bbb > vars.bb then
    vars.by1 = vars.bbb
  else
    vars.by1 = vars.bb
  end
  if vars.b < vars.bb then
    if vars.b < vars.bbb then
      vars.by2 = vars.b
    else
      vars.by2 = vars.bbb
    end
  elseif vars.bbb < vars.bb then
    vars.by2 = vars.bbb
  else
    vars.by2 = vars.bb
  end
  if vars.c > vars.cc then
    if vars.c > vars.ccc then
      vars.cz1 = vars.c
    else
      vars.cz1 = vars.ccc
    end
  elseif vars.ccc > vars.cc then
    vars.cz1 = vars.ccc
  else
    vars.cz1 = vars.cc
  end
  if vars.c < vars.cc then
    if vars.c < vars.ccc then
      vars.cz2 = vars.c
    else
      vars.cz2 = vars.ccc
    end
  elseif vars.ccc < vars.cc then
    vars.cz2 = vars.ccc
  else
    vars.cz2 = vars.cc
  end
  vars.ra = (vars.ax1 + vars.ax2) / 2
  vars.rb = (vars.by1 + vars.by2) / 2
  vars.rc = (vars.cz1 + vars.cz2) / 2
  MoveCamera(duration, vars.ra, vars.rb, vars.rc + -0.25)
end

function MoveCameraBetween3(unit1, unit2, unit3, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit1)
  vars.aa, vars.bb, vars.cc = GetUnitPos(unit2)
  vars.aaa, vars.bbb, vars.ccc = GetUnitPos(unit3)
  if vars.a > vars.aa then
    if vars.a > vars.aaa then
      vars.ax1 = vars.a
    else
      vars.ax1 = vars.aaa
    end
  elseif vars.aaa > vars.aa then
    vars.ax1 = vars.aaa
  else
    vars.ax1 = vars.aa
  end
  if vars.a < vars.aa then
    if vars.a < vars.aaa then
      vars.ax2 = vars.a
    else
      vars.ax2 = vars.aaa
    end
  elseif vars.aaa < vars.aa then
    vars.ax2 = vars.aaa
  else
    vars.ax2 = vars.aa
  end
  if vars.b > vars.bb then
    if vars.b > vars.bbb then
      vars.by1 = vars.b
    else
      vars.by1 = vars.bbb
    end
  elseif vars.bbb > vars.bb then
    vars.by1 = vars.bbb
  else
    vars.by1 = vars.bb
  end
  if vars.b < vars.bb then
    if vars.b < vars.bbb then
      vars.by2 = vars.b
    else
      vars.by2 = vars.bbb
    end
  elseif vars.bbb < vars.bb then
    vars.by2 = vars.bbb
  else
    vars.by2 = vars.bb
  end
  if vars.c > vars.cc then
    if vars.c > vars.ccc then
      vars.cz1 = vars.c
    else
      vars.cz1 = vars.ccc
    end
  elseif vars.ccc > vars.cc then
    vars.cz1 = vars.ccc
  else
    vars.cz1 = vars.cc
  end
  if vars.c < vars.cc then
    if vars.c < vars.ccc then
      vars.cz2 = vars.c
    else
      vars.cz2 = vars.ccc
    end
  elseif vars.ccc < vars.cc then
    vars.cz2 = vars.ccc
  else
    vars.cz2 = vars.cc
  end
  vars.a = (vars.ax1 + vars.ax2) / 2
  vars.b = (vars.by1 + vars.by2) / 2
  vars.c = (vars.cz1 + vars.cz2) / 2
  MoveCamera(duration, vars.a, vars.b, vars.c - 0.1 + -0.25)
end

function MoveCameraToUnit(unit, duration)
  vars.a1, vars.b1, vars.c1 = GetUnitPos(unit)
  MoveCamera(duration, vars.a1, vars.b1, vars.c1 + -0.25)
end

function MoveCameraToUnit(unit, duration)
  vars.a, vars.b, vars.c = GetUnitPos(unit)
  MoveCamera(duration, vars.a, vars.b, vars.c + -0.25)
end

function MoveUnitBy(unit, distanceX, distanceZ, frames)
  SetUnitMotion(unit, 0)
  SetUnitFixMotionFlag(unit, false)
  vars.a, vars.b, vars.c = GetUnitPos(unit)
  vars.cnt = frames
  while vars.cnt > 0 do
    vars.a = vars.a + distanceX / frames
    vars.c = vars.c + distanceZ / frames
    SetUnitPos(unit, vars.a, vars.b, vars.c)
    WaitFrame(1)
    vars.cnt = vars.cnt - 1
  end
  SetUnitMotion(unit, 1)
  SetUnitFixMotionFlag(unit, false)
end

function MoveUnitBy(unit, distanceX, distanceZ, frames)
  vars.a, vars.b, vars.c = GetUnitPos(unit)
  vars.cnt = frames
  while vars.cnt > 0 do
    vars.a = vars.a + distanceX / frames
    vars.c = vars.c + distanceZ / frames
    SetUnitPos(unit, vars.a, vars.b, vars.c)
    WaitFrame(1)
    vars.cnt = vars.cnt - 1
  end
end

function MoveUnitBy(unit, distanceX, distanceZ, frames, changeMotion)
  if changeMotion == true then
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
  end
  vars.a, vars.b, vars.c = GetUnitPos(unit)
  vars.cnt = frames
  while vars.cnt > 0 do
    vars.a = vars.a + distanceX / frames
    vars.c = vars.c + distanceZ / frames
    SetUnitPos(unit, vars.a, vars.b, vars.c)
    WaitFrame(1)
    vars.cnt = vars.cnt - 1
  end
  if changeMotion == true then
    SetUnitMotion(unit, 1)
    SetUnitFixMotionFlag(unit, false)
  end
end

function MoveUnitBy(unit, distanceX, distanceZ, frames, keepMotion)
  vars.a, vars.b, vars.c = GetUnitPos(unit)
  vars.cnt = frames
  if keepMotion ~= 1 then
    SetUnitMotion(unit, 0)
    SetUnitFixMotionFlag(unit, false)
  end
  while vars.cnt > 0 do
    vars.a = vars.a + distanceX / frames
    vars.c = vars.c + distanceZ / frames
    SetUnitPos(unit, vars.a, vars.b, vars.c)
    WaitFrame(1)
    vars.cnt = vars.cnt - 1
  end
  SetUnitMotion(unit, 1)
  SetUnitFixMotionFlag(unit, false)
end

function PlacePartyNearHero()
  Pass()
  vars.PT1 = GetChrType(1)
  vars.PT2 = GetChrType(2)
  vars.x, vars.y, vars.z = GetUnitPos(0)
  vars.dir = GetUnitDir(0)
  if vars.dir == 6 then
    vars.dir = 1
  end
  if vars.dir == 4 then
    vars.dir = 2
  end
  if vars.dir == 7 then
    vars.dir = 0
  end
  if vars.dir == 5 then
    vars.dir = 0
  end
  if vars.PT1 ~= -1 then
    vars.P1t = {
      0.2,
      -0.3,
      -0.2,
      -0.3,
      -0.2,
      0.3,
      0.2,
      0.3
    }
    SetUnitPos(1, vars.x + vars.P1t[vars.dir * 2 + 1], vars.y, vars.z + vars.P1t[vars.dir * 2 + 2])
    SetUnitDir(1, vars.dir)
  end
  if vars.PT2 ~= -1 then
    vars.P2t = {
      0.4,
      -0.15,
      -0.4,
      -0.15,
      -0.4,
      0.15,
      0.4,
      0.15
    }
    SetUnitPos(2, vars.x + vars.P2t[vars.dir * 2 + 1], vars.y, vars.z + vars.P2t[vars.dir * 2 + 2])
    SetUnitDir(2, vars.dir)
  end
end

function PlacePartyNearHero()
  Pass()
  vars.PT1 = GetChrType(1)
  vars.PT2 = GetChrType(2)
  vars.x, vars.y, vars.z = GetUnitPos(0)
  vars.dir = GetUnitDir(0)
  if vars.dir == 6 then
    vars.dir = 1
  elseif vars.dir == 4 then
    vars.dir = 2
  elseif vars.dir == 7 then
    vars.dir = 0
  elseif vars.dir == 5 then
    vars.dir = 0
  end
  if vars.PT1 ~= -1 then
    vars.P1t = {
      0.2,
      -0.3,
      -0.2,
      -0.3,
      -0.2,
      0.3,
      0.2,
      0.3
    }
    SetUnitPos(1, vars.x + vars.P1t[vars.dir * 2 + 1], vars.y, vars.z + vars.P1t[vars.dir * 2 + 2])
    SetUnitDir(1, vars.dir)
  end
  if vars.PT2 ~= -1 then
    vars.P2t = {
      0.4,
      -0.15,
      -0.4,
      -0.15,
      -0.4,
      0.15,
      0.4,
      0.15
    }
    SetUnitPos(2, vars.x + vars.P2t[vars.dir * 2 + 1], vars.y, vars.z + vars.P2t[vars.dir * 2 + 2])
    SetUnitDir(2, vars.dir)
  end
end

function PlacePartyNearHero()
  Pass()
  vars.PT1 = GetChrType(1)
  vars.PT2 = GetChrType(2)
  vars.x, vars.y, vars.z = GetUnitPos(0)
  vars.dir = GetUnitDir(0)
  if vars.PT1 ~= -1 then
    vars.P1t = {
      0.2,
      -0.3,
      -0.2,
      -0.3,
      -0.2,
      0.3,
      0.2,
      0.3
    }
    SetUnitPos(1, vars.x + vars.P1t[vars.dir * 2 + 1], vars.y, vars.z + vars.P1t[vars.dir * 2 + 2])
    SetUnitDir(1, GetUnitDir(0))
  end
  if vars.PT2 ~= -1 then
    vars.P2t = {
      0.4,
      -0.15,
      -0.4,
      -0.15,
      -0.4,
      0.15,
      0.4,
      0.15
    }
    SetUnitPos(2, vars.x + vars.P2t[vars.dir * 2 + 1], vars.y, vars.z + vars.P2t[vars.dir * 2 + 2])
    SetUnitDir(2, GetUnitDir(0))
  end
end

function PushBackUnit(unit, stepX, stepZ)
  vars.BACK_X = stepX
  vars.BACK_Z = stepZ
  vars.UNIT = unit
  vars.COUNT = 0
  vars.ax, vars.ay, vars.az = GetUnitPos(vars.UNIT)
  vars.cnt = 10
  while vars.cnt > 0 do
    vars.ax = vars.ax + vars.BACK_X
    vars.az = vars.az + vars.BACK_Z
    SetUnitPos(vars.UNIT, vars.ax, vars.ay, vars.az)
    WaitFrame(1)
    vars.cnt = vars.cnt - 1
  end
end

function ReadUnitPos(unit)
  vars.x, vars.y, vars.z = GetUnitPos(unit)
end

function SetCameraToUnit(unit)
  EventCameraMode()
  vars.a, vars.b, vars.c = GetUnitPos(unit)
  SetCameraPos(vars.a, vars.b, vars.c + -0.25)
end

function ShowPersonMessage(number)
  vars.NUM = number - 1
  vars.PERSON_MES = vars.NUM + vars.PERSON + vars.SEX * 7
  SetMes(vars.PERSON_MES)
  WaitTime(0.5)
end

function SpinUnit(unit)
  vars.dir = GetUnitDir(unit)
  vars.dir2 = vars.dir + 1
  vars.dir3 = vars.dir2 + 1
  vars.dir4 = vars.dir3 + 1
  if vars.dir4 > 3 then
    vars.dir4 = vars.dir4 - 4
  end
  if vars.dir3 > 3 then
    vars.dir3 = vars.dir3 - 4
  end
  if vars.dir2 > 3 then
    vars.dir2 = vars.dir2 - 4
  end
  SetUnitDir(unit, vars.dir4)
  WaitFrame(6)
  SetUnitDir(unit, vars.dir3)
  WaitFrame(6)
  SetUnitDir(unit, vars.dir2)
  WaitFrame(6)
  SetUnitDir(unit, vars.dir)
end

function SpinUnit(unit, direction)
  local count = 0
  while count < 4 do
    direction = direction + 1
    count = count + 1
    if direction > 3 then
      direction = 0
    end
    SetUnitDir(unit, direction)
    WaitFrame(5)
  end
end

function TurnToUnit(unit, target)
  vars.x1, vars.y1, vars.z1 = GetUnitPos(unit)
  vars.x2, vars.y2, vars.z2 = GetUnitPos(target)
  if vars.z1 <= vars.z2 then
    if vars.x1 <= vars.x2 then
      SetUnitDir(unit, 1)
    else
      SetUnitDir(unit, 0)
    end
  elseif vars.x1 <= vars.x2 then
    SetUnitDir(unit, 2)
  else
    SetUnitDir(unit, 3)
  end
end

function TurnToUnit(unit, target)
  vars.x1, vars.y, vars.z1 = GetUnitPos(unit)
  vars.x2, vars.y, vars.z2 = GetUnitPos(target)
  if vars.z1 <= vars.z2 then
    if vars.x1 <= vars.x2 then
      SetUnitDir(unit, 1)
    else
      SetUnitDir(unit, 0)
    end
  elseif vars.x1 <= vars.x2 then
    SetUnitDir(unit, 2)
  else
    SetUnitDir(unit, 3)
  end
end
