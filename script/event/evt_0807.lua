do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 996-998
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1000-1006
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function JumpUnit(unit, height) -- lines 1008-1019
    local1.t = {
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
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  ChangeMap(47, 0, 0)
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  DispExtraCharacter(false)
  LoadMesData("d0213.msg")
  local1.HEROINE = LoadUnit(1, 19)
  if CheckGameFlag(2017) == true then
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  elseif CheckGameFlag(2018) == true then
    local1.UNITHERO = LoadUnit(21, 1, 1, 1)
  elseif CheckGameFlag(2019) == true then
    local1.UNITHERO = LoadUnit(21, 2, 1, 1)
  elseif CheckGameFlag(2020) == true then
    local1.UNITHERO = LoadUnit(21, 3, 1, 1)
  elseif CheckGameFlag(2021) == true then
    local1.UNITHERO = LoadUnit(21, 4, 1, 1)
  elseif CheckGameFlag(2022) == true then
    local1.UNITHERO = LoadUnit(21, 5, 1, 1)
  elseif CheckGameFlag(2023) == true then
    local1.UNITHERO = LoadUnit(21, 6, 1, 1)
  elseif CheckGameFlag(2024) == true then
    local1.UNITHERO = LoadUnit(21, 7, 1, 1)
  elseif CheckGameFlag(2025) == true then
    local1.UNITHERO = LoadUnit(21, 8, 1, 1)
  elseif CheckGameFlag(2026) == true then
    local1.UNITHERO = LoadUnit(21, 9, 1, 1)
  elseif CheckGameFlag(2027) == true then
    local1.UNITHERO = LoadUnit(21, 10, 1, 1)
  elseif CheckGameFlag(2028) == true then
    local1.UNITHERO = LoadUnit(21, 11, 1, 1)
  elseif CheckGameFlag(2029) == true then
    local1.UNITHERO = LoadUnit(21, 12, 1, 1)
  elseif CheckGameFlag(2030) == true then
    local1.UNITHERO = LoadUnit(21, 13, 1, 1)
  elseif CheckGameFlag(2031) == true then
    local1.UNITHERO = LoadUnit(21, 14, 1, 1)
  else
    local1.UNITHERO = LoadUnit(21, 0, 1, 1)
  end
  if CheckGameFlag(2032) == true then
    local1.RUCIFY = LoadUnit(21, 1, 0, 5)
  else
    local1.RUCIFY = LoadUnit(21, 8, 0, 5)
  end
  SetUnitPos(0, 0, -0.5078, 0)
  SetUnitPos(local1.UNITHERO, 0.5, 0.0078, 0.25)
  SetUnitPos(local1.HEROINE, 0.65, 0.0078, -0.05)
  SetUnitPos(local1.RUCIFY, 0.25, 0.0078, 0.45)
  SetUnitDir(local1.UNITHERO, 3)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.RUCIFY, 3)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  EventCameraMode()
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveCamera(20, local1.x - 0.15, local1.y, local1.z + 0.25 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 0)
  StartEmotion(local1.UNITHERO, 2, 96, false)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  SetUnitDir(local1.HEROINE, 0)
  WaitTime(1)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveCamera(45, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 10)
  WaitTime(1.5)
  EndEmotion(local1.HEROINE)
  WaitTime(1)
  SetMes(7)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveCamera(20, local1.x - 0.15, local1.y, local1.z + 0.25 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  SetUnitDir(local1.UNITHERO, 2)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 7)
  SetMes(10)
  WaitTime(0.5)
  WaitTime(1)
  EndEmotion(local1.UNITHERO)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveCamera(45, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetUnitDir(local1.RUCIFY, 2)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 15, 96, false)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 3)
  WaitTime(0.4)
  SetUnitDir(local1.UNITHERO, 2)
  WaitTime(0.4)
  WaitTime(0.4)
  SetUnitDir(local1.UNITHERO, 1)
  WaitTime(1)
  SetMes(12)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  local1.x, local1.y, local1.z = GetUnitPos(local1.RUCIFY)
  MoveCamera(30, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.RUCIFY, 22)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  SetUnitDir(local1.UNITHERO, 0)
  local1.x, local1.y, local1.z = GetUnitPos(local1.UNITHERO)
  MoveCamera(20, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.1)
  StartEmotion(local1.UNITHERO, 15, 96, false)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.HEROINE)
  MoveCamera(60, local1.x, local1.y, local1.z + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  StartEmotion(local1.HEROINE, 10)
  WaitTime(1.5)
  EndEmotion(local1.HEROINE)
  WaitTime(1)
  SetMes(16)
  WaitTime(0.5)
  WaitTime(1)
  PlaySe(42)
  Fadeout(true, false, 1, 30)
  WaitFade()
  EndEmotion(local1.RUCIFY)
  UnloadMesData()
  OffGameFlag(4000)
  ChangeScript("/script/event/evt_0808.lbn")
  return
end
