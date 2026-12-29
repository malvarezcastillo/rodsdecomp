do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 994-996
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function JumpUnit(unit, height) -- lines 998-1009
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

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1011-1088
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.aaa, local1.bbb, local1.ccc = GetUnitPos(unit3)
    if local1.a > local1.aa then
      if local1.a > local1.aaa then
        local1.ax1 = local1.a
      else
        local1.ax1 = local1.aaa
      end
    elseif local1.aaa > local1.aa then
      local1.ax1 = local1.aaa
    else
      local1.ax1 = local1.aa
    end
    if local1.a < local1.aa then
      if local1.a < local1.aaa then
        local1.ax2 = local1.a
      else
        local1.ax2 = local1.aaa
      end
    elseif local1.aaa < local1.aa then
      local1.ax2 = local1.aaa
    else
      local1.ax2 = local1.aa
    end
    if local1.b > local1.bb then
      if local1.b > local1.bbb then
        local1.by1 = local1.b
      else
        local1.by1 = local1.bbb
      end
    elseif local1.bbb > local1.bb then
      local1.by1 = local1.bbb
    else
      local1.by1 = local1.bb
    end
    if local1.b < local1.bb then
      if local1.b < local1.bbb then
        local1.by2 = local1.b
      else
        local1.by2 = local1.bbb
      end
    elseif local1.bbb < local1.bb then
      local1.by2 = local1.bbb
    else
      local1.by2 = local1.bb
    end
    if local1.c > local1.cc then
      if local1.c > local1.ccc then
        local1.cz1 = local1.c
      else
        local1.cz1 = local1.ccc
      end
    elseif local1.ccc > local1.cc then
      local1.cz1 = local1.ccc
    else
      local1.cz1 = local1.cc
    end
    if local1.c < local1.cc then
      if local1.c < local1.ccc then
        local1.cz2 = local1.c
      else
        local1.cz2 = local1.ccc
      end
    elseif local1.ccc < local1.cc then
      local1.cz2 = local1.ccc
    else
      local1.cz2 = local1.cc
    end
    local1.a = (local1.ax1 + local1.ax2) / 2
    local1.b = (local1.by1 + local1.by2) / 2
    local1.c = (local1.cz1 + local1.cz2) / 2
    MoveCamera(duration, local1.a, local1.b, local1.c - 0.1 + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1090-1093
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1095-1126
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  local1.camera = GetCameraDist()
  DispExtraCharacter(false)
  ChangeCameraDist(120)
  DispExtraCharacter(false)
  OnGameFlag(4000)
  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.VISERUK = LoadUnit(3, 5)
  local1.LICIRU = LoadUnit(4, 19)
  local1.LABOZAKO1 = LoadUnit(19, 102)
  SetUnitScriptFile(local1.LABOZAKO1, "/script/event/labo2_evt_002.lbn")
  SetUnitPos(0, -9.2, 0.0078, -4)
  SetUnitPos(local1.VISERUK, -8.8, 0.0078, -3.8)
  SetUnitPos(local1.LICIRU, -9.5, 0.0078, -3.6)
  SetUnitPos(local1.LABOZAKO1, -9, 0.0078, -5.5)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitDir(0, 2)
  SetUnitDir(local1.VISERUK, 3)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.LABOZAKO1, 0)
  LoadMesData("d0813.msg")
  SetCameraToUnit(local1.LABOZAKO1)
  SetCameraPos(-9.2, 0.0078, -6)
  WaitTime(1)
  Fadein(true, false, 60)
  StopBgm(60)
  WaitFade()
  PlayBgm(27, 0)
  SetBgmVolume(127, 60)
  SetFieldBgmNo(27)
  SetUnitMotion(local1.LABOZAKO1, 3)
  SetUnitFixMotionFlag(local1.LABOZAKO1, false)
  WaitTime(0.5)
  MoveCameraToUnit(local1.LICIRU, 30)
  WaitMoveCamera()
  StartEmotion(local1.LICIRU, 0)
  WaitTime(0.5)
  JumpUnit(local1.LICIRU, 0.5)
  EndEmotion(local1.LICIRU)
  WaitTime(0.2)
  SetMesAsync(0)
  CharCameraMode(local1.LICIRU)
  StartEmotion(local1.LICIRU, 15)
  SetUnitMotion(local1.LICIRU, 0)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.LICIRU)
  local1.cnt = 18
  while local1.cnt > 0 do
    local1.x = local1.x - 0.005
    local1.z = local1.z + 0.008
    SetUnitPos(local1.LICIRU, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.2)
  WaitMes()
  EndEmotion(local1.LICIRU)
  SetCameraToUnit(local1.LICIRU)
  MoveCameraBetween3(0, local1.VISERUK, local1.LICIRU, 30)
  WaitMoveCamera()
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  MoveUnit(local1.LICIRU, 0.1, 0, -0.25, true)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadMesData()
  ClearTalkInfo()
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  CharCameraMode(0)
  DispExtraCharacter(true)
  ChangeCameraDist(GetWorkValue(0), 1)
  WaitCameraDist()
  Fadein(true, true, 60)
  WaitTime(0.5)
  OffGameFlag(4000)
end
