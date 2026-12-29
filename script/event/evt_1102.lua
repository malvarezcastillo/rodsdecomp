Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 999-1001
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1003-1080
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
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1081-1084
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1086-1117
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

  OnGameFlag(4001)
  OnGameFlag(4004)
  OnGameFlag(4000)
  OnGameFlag(4006)
  OnGameFlag(4007)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4000)
  local1.UNITHERO = LoadUnit(0, 0)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.LICIRU = LoadUnit(4, 19)
  local1.VISERUK = LoadUnit(3, 5)
  local1.SUKIKYO = LoadUnit(19, 79)
  UnloadParts(local1.UNITHERO, 2)
  UnloadParts(local1.VISERUK, 2)
  UnloadParts(local1.LICIRU, 2)
  UnloadParts(local1.RUCIFY, 2)
  SetUnitPos(local1.UNITHERO, -0.3, 0.5078, 0)
  SetUnitPos(local1.LICIRU, -0.55, 0.5078, 0.15)
  SetUnitPos(local1.RUCIFY, -0.1, 0.5078, 0.1)
  SetUnitPos(local1.VISERUK, -0.5, 0.5078, -0.3)
  SetUnitPos(local1.SUKIKYO, 0.05, 0.5078, -0.55)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitDir(local1.SUKIKYO, 0)
  RegistTalkInfoL("枢機卿", "Cardinal　", "Cardinal　", local1.SUKIKYO, 70, 450)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.5)
  SetUnitMotion(local1.SUKIKYO, 8)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  LoadMesData("d1102.msg")
  EventCameraMode()
  MoveCameraBetween3(local1.VISERUK, local1.RUCIFY, local1.SUKIKYO, 10)
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  Fadein(true, false, 10)
  WaitTime(0.5)
  SetUnitMotion(local1.UNITHERO, 1)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 1)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 0, 96, true)
  WaitTime(0.1)
  StartEmotion(local1.VISERUK, 0)
  WaitTime(0.1)
  StartEmotion(local1.RUCIFY, 0)
  WaitTime(0.1)
  StartEmotion(local1.LICIRU, 0)
  WaitTime(0.5)
  SetUnitMotion(local1.SUKIKYO, 1)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  EndEmotion(local1.VISERUK)
  EndEmotion(local1.RUCIFY)
  EndEmotion(local1.LICIRU)
  SetEventMoveSpeedRate(local1.SUKIKYO, 0.2)
  MoveUnit(local1.VISERUK, 0.35, 0, -0.1, true)
  WaitMoveUnit(local1.VISERUK)
  SetUnitMotion(local1.VISERUK, 3)
  PlaySe(16)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(0.2)
  SetUnitMotion(local1.SUKIKYO, 0)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUKIKYO)
  local1.cnt = 20
  while local1.cnt > 0 do
    local1.x = local1.x + 0.005
    local1.z = local1.z - 0.005
    SetUnitPos(local1.SUKIKYO, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  SetUnitMotion(local1.SUKIKYO, 1)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  MoveCameraToUnit(local1.SUKIKYO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  ClearTalkInfo()
  RegistTalkInfoL("枢機卿", "Cardinal　", "Cardinal　", local1.SUKIKYO)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetMes(2)
  WaitTime(0.5)
  MoveCameraToUnit(local1.UNITHERO, 30)
  WaitMoveCamera()
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  MoveCameraToUnit(local1.SUKIKYO, 30)
  WaitMoveCamera()
  StartEmotion(local1.SUKIKYO, 10)
  WaitTime(1.5)
  EndEmotion(local1.SUKIKYO)
  WaitTime(0.5)
  SetMes(4)
  MoveCameraToUnit(local1.UNITHERO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  MoveCameraToUnit(local1.SUKIKYO, 30)
  WaitMoveCamera()
  CharCameraMode(local1.SUKIKYO)
  WaitTime(0.5)
  SetUnitMotion(local1.SUKIKYO, 0)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUKIKYO)
  local1.cnt = 40
  while local1.cnt > 0 do
    local1.x = local1.x + 0.0025
    local1.z = local1.z - 0.0025
    SetUnitPos(local1.SUKIKYO, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(0.5)
  SetFieldBgmNo(19)
  SetMes(6)
  StopBgm(60)
  SetUnitDir(local1.SUKIKYO, 3)
  WaitTime(0.2)
  SetEventMoveSpeedRate(local1.SUKIKYO, 1)
  SetUnitMotion(local1.SUKIKYO, 14)
  WaitTime(0.5)
  local1.x1, local1.y1, local1.z1 = GetUnitPos(local1.SUKIKYO)
  SetCameraToUnit(local1.SUKIKYO)
  local1.EFF1 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 197, false, 1)
  PlaySe(395)
  WaitTime(0.7)
  MoveCamera(50, 0, 0.3, 0, true)
  WaitMoveCamera()
  local1.EFF2 = CreateEffect(local1.x1, local1.y1 + 0.5, local1.z1, 2, 227, false, 1.5)
  PlaySe(544)
  WaitTime(2.5)
  local1.EFF3 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 237, false, 1.5)
  PlaySe(541)
  WaitTime(1.2)
  Fadeout(true, false, 1, 5)
  Fadein(true, false, 10)
  Fadeout(true, false, 1, 40)
  WaitFade()
  UnloadUnit(local1.SUKIKYO)
  local1.SUKIKYO2 = LoadUnit(19, 80)
  local1.SUKIKYO3 = LoadUnit(19, 84)
  local1.SUKIKYO4 = LoadUnit(19, 85)
  SetUnitPos(local1.SUKIKYO2, local1.x1, local1.y1, local1.z1)
  SetUnitPos(local1.SUKIKYO3, local1.x1, local1.y1, local1.z1)
  SetUnitPos(local1.SUKIKYO4, local1.x1, local1.y1, local1.z1)
  SetUnitScriptFile(local1.SUKIKYO2, "/script/event/evt_1103.lbn")
  PlayBgm(19)
  local1.EFF3 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 237, false, 1.5)
  PlaySe(541)
  Fadein(true, false, 30)
  WaitFade()
  MoveCamera(50, 0, -0.3, 0, true)
  WaitMoveCamera()
  WaitTime(2)
  MoveCameraToUnit(local1.UNITHERO, 20)
  WaitMoveCamera()
  StartEmotion(local1.UNITHERO, 0, 96, true)
  WaitTime(0.1)
  StartEmotion(local1.VISERUK, 0)
  WaitTime(0.1)
  StartEmotion(local1.RUCIFY, 0)
  WaitTime(0.1)
  StartEmotion(local1.LICIRU, 0)
  WaitTime(0.5)
  SetUnitMotion(local1.SUKIKYO, 1)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  EndEmotion(local1.VISERUK)
  EndEmotion(local1.RUCIFY)
  EndEmotion(local1.LICIRU)
  WaitTime(0.2)
  StartEmotion(local1.RUCIFY, 15)
  WaitTime(0.5)
  SetMes(7)
  EndEmotion(local1.RUCIFY)
  MoveUnit(local1.LICIRU, 0.05, 0, -0.3, true)
  WaitMoveUnit(local1.LICIRU)
  SetUnitDir(local1.LICIRU, 1)
  WaitTime(0.2)
  SetUnitDir(local1.LICIRU, 2)
  WaitTime(0.2)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  MoveCameraToUnit(local1.VISERUK, 30)
  StartEmotion(local1.VISERUK, 10)
  WaitTime(1.5)
  EndEmotion(local1.VISERUK)
  WaitTime(0.5)
  SetMes(9)
  MoveCameraBetween3(local1.VISERUK, local1.RUCIFY, local1.LICIRU, 30)
  WaitMoveCamera()
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.UNITHERO)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  CharCameraMode(0)
  SetUnitDir(0, 2)
  PlacePartyNearHero()
  ChangeCameraDist(local1.camera, 1)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4000)
end
