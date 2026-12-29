Fadeout(true, true, 0, 60)
WaitFade()
PartyIn(0, 0)
do
  local local1 = {}
  local1.x, local1.y, local1.z = 0

  local function MoveCameraToUnit(unit, duration) -- lines 1000-1002
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    MoveCamera(duration, local1.a, local1.b, local1.c + -0.25)
  end

  local function MoveCameraBetween3(unit1, unit2, unit3, duration) -- lines 1004-1081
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

  local function SetCameraToUnit(unit) -- lines 1083-1086
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.camera = GetCameraDist()
  local1.SUKIKYO2 = SearchUnitID(19, 80)
  local1.SUKIKYO3 = SearchUnitID(19, 84)
  local1.SUKIKYO4 = SearchUnitID(19, 85)
  UnloadUnit(local1.SUKIKYO2)
  UnloadUnit(local1.SUKIKYO3)
  UnloadUnit(local1.SUKIKYO4)
  OnGameFlag(4001)
  OnGameFlag(4000)
  ChangeCameraDist(130)
  HideParty(0, true)
  HideParty(1, true)
  HideParty(2, true)
  local1.UNITHERO = LoadUnit(0, 0)
  local1.RUCIFY = LoadUnit(2, 1)
  UnloadParts(local1.UNITHERO, 2)
  UnloadParts(local1.RUCIFY, 2)
  local1.SUKIKYO2 = LoadUnit(19, 80)
  local1.SUKIKYO3 = LoadUnit(19, 84)
  local1.SUKIKYO4 = LoadUnit(19, 85)
  SetUnitPos(local1.UNITHERO, -0.23, 0.5078, 0.3)
  SetUnitPos(local1.RUCIFY, -0.1, 0.5078, 0.6)
  SetUnitPos(local1.SUKIKYO2, 0.15, 0.5078, -0.15000000000000002)
  SetUnitPos(local1.SUKIKYO3, 0.15, 0.5078, -0.15000000000000002)
  SetUnitPos(local1.SUKIKYO4, 0.15, 0.5078, -0.15000000000000002)
  SetUnitDir(local1.UNITHERO, 2)
  SetUnitDir(local1.RUCIFY, 2)
  SetUnitDir(local1.SUKIKYO2, 0)
  SetUnitDir(local1.SUKIKYO3, 0)
  SetUnitDir(local1.SUKIKYO4, 0)
  SetUnitMotion(local1.UNITHERO, 2)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  SetUnitMotion(local1.RUCIFY, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  EventCameraMode()
  MoveCameraToUnit(local1.SUKIKYO2, 10)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", local1.UNITHERO)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  StopBgm(120)
  LoadMesData("d1103.msg")
  WaitTime(1)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  local1.KA = PlaySe(77)
  Fadeout(true, false, 1, 10)
  WaitFade()
  Fadein(true, false, 10)
  WaitFade()
  StopSe(local1.KA)
  WaitTime(0.5)
  ShakeCamera(-1, 0.2)
  local1.KA = PlaySe(77)
  Fadeout(true, false, 1, 10)
  WaitFade()
  Fadein(true, false, 10)
  WaitFade()
  StopSe(local1.KA)
  local1.x1, local1.y1, local1.z1 = GetUnitPos(local1.SUKIKYO2)
  local1.EFF2 = CreateEffect(local1.x1, local1.y1 + 0.2, local1.z1, 2, 221, false, 1.5)
  SetUnitAlpha(local1.SUKIKYO3, 0.5, 3)
  SetUnitAlpha(local1.SUKIKYO4, 0.5, 3)
  WaitTime(3)
  local1.KA = PlaySe(77)
  Fadeout(true, false, 1, 10)
  WaitFade()
  DeleteEffect(local1.EFF2)
  Fadein(true, false, 10)
  local1.EFF1 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 237, false, 1.5)
  PlaySe(541)
  WaitTime(0.2)
  StopSe(local1.KA)
  WaitFade()
  SetUnitAlpha(local1.SUKIKYO3, 0.2, 1)
  SetUnitAlpha(local1.SUKIKYO4, 0.2, 1)
  WaitTime(1)
  Fadeout(true, false, 1, 60)
  WaitFade()
  UnloadUnit(local1.SUKIKYO2)
  UnloadUnit(local1.SUKIKYO3)
  UnloadUnit(local1.SUKIKYO4)
  ShakeCamera(0, 0)
  local1.SUKIKYO = LoadUnit(19, 79)
  SetUnitPos(local1.SUKIKYO, local1.x1, local1.y1, local1.z1)
  RegistTalkInfoL("枢機卿", "Cardinal　", "Cardinal　", local1.SUKIKYO, 70, 450)
  PlayBgm(21, 0)
  local1.LICIRU = LoadUnit(4, 19)
  local1.VISERUK = LoadUnit(3, 5)
  UnloadParts(local1.VISERUK, 2)
  UnloadParts(local1.LICIRU, 2)
  SetUnitPos(local1.LICIRU, -0.56, 0.5078, 0.65)
  SetUnitPos(local1.VISERUK, -0.55, 0.5078, 0.2)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.VISERUK, 2)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  SetUnitMotion(local1.VISERUK, 2)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  Fadein(true, false, 60)
  local1.EFF2 = CreateEffect(local1.x1, local1.y1, local1.z1, 2, 252, false, 1.5)
  WaitFade()
  WaitTime(0.5)
  SetUnitMotion(local1.SUKIKYO, 0)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SUKIKYO)
  local1.cnt = 40
  while local1.cnt > 0 do
    local1.x = local1.x + 0.002
    local1.z = local1.z - 0.002
    SetUnitPos(local1.SUKIKYO, local1.x, local1.y, local1.z)
    WaitFrame(1)
    local1.cnt = local1.cnt - 1
  end
  WaitTime(1)
  SetUnitMotion(local1.SUKIKYO, 7)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  WaitTime(0.2)
  PlaySe(75)
  SetUnitMotion(local1.SUKIKYO, 8)
  SetUnitFixMotionFlag(local1.SUKIKYO, false)
  WaitTime(1)
  SetBgmVolume(127, 120)
  SetMes(0)
  MoveCameraToUnit(local1.UNITHERO, 30)
  WaitMoveCamera()
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  MoveCameraToUnit(local1.SUKIKYO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(1)
  MoveCameraToUnit(local1.UNITHERO, 30)
  WaitMoveCamera()
  StartAutoEmotion(local1.UNITHERO, 0, 1, 96, true)
  WaitTime(0.5)
  SetMes(2)
  MoveCameraToUnit(local1.SUKIKYO, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  local1.x2, local1.y2, local1.z2 = GetUnitPos(local1.SUKIKYO)
  local1.EFF2 = CreateEffect(local1.x2 + 0.1, local1.y2, local1.z2, 2, 205, false, 0.6)
  PlaySe(553)
  WaitTime(0.5)
  SetUnitAlpha(local1.SUKIKYO, 0, 2)
  WaitUnitAlpha(local1.SUKIKYO)
  MoveCameraBetween3(local1.VISERUK, local1.RUCIFY, local1.LICIRU, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitMotion(local1.UNITHERO, 1)
  SetUnitFixMotionFlag(local1.UNITHERO, false)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(0.5)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(0.5)
  SetUnitMotion(local1.RUCIFY, 1)
  SetUnitFixMotionFlag(local1.RUCIFY, false)
  WaitTime(0.5)
  SetUnitMotion(local1.VISERUK, 1)
  SetUnitFixMotionFlag(local1.VISERUK, false)
  WaitTime(1)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  EndEmotion(local1.UNITHERO)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.LICIRU, 2)
  SetUnitDir(local1.VISERUK, 1)
  SetMes(6)
  WaitTime(0.5)
  StartEmotion(local1.UNITHERO, 10)
  WaitTime(1.5)
  EndEmotion(local1.UNITHERO)
  SetMes(7)
  WaitTime(0.5)
  MoveUnit(local1.UNITHERO, 0.4, 0, -2, true)
  WaitTime(0.2)
  MoveUnit(local1.VISERUK, 0.4, 0, -2, true)
  WaitTime(0.2)
  MoveUnit(local1.RUCIFY, 0.4, 0, -2, true)
  WaitTime(0.2)
  MoveUnit(local1.LICIRU, 0.4, 0, -2, true)
  WaitTime(1)
  Fadeout(true, false, 0, 60)
  StopBgm(120)
  WaitFrame(120)
  WaitFade()
  SetGameProgress(1200)
  AddGuildFame(400)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.SUKIKYO)
  UnloadUnit(local1.UNITHERO)
  UnloadMesData()
  HideParty(0, false)
  HideParty(1, false)
  HideParty(2, false)
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  ChangeMap(73, 0, 0)
  ChangeScript("/script/event/evt_1200.lbn")
  do return end
  CharCameraMode(0)
  Fadein(true, false, 60)
  WaitFade()
end
