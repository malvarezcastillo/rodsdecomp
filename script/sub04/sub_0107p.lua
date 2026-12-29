Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0107p.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1002-1009
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1011-1030
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  local1.UNITID = 51
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  DispExtraCharacter(false)
  local1.MINT = LoadUnit(20, local1.UNITID)
  local1.DNA = LoadUnit(20, 7)
  SetUnitPos(local1.MINT, local1.X, local1.Y, local1.Z)
  local2, local3, local4 = GetUnitPos(local1.MINT)
  SetUnitPos(local1.DNA, local2 - 0.25, local3, local4 + 0.15)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ミント ", "Mint 　", "Mint 　", local1.MINT)
  RegistTalkInfoL("男爵", "Baron　", "Baron　", local1.DNA)
  local2, local3, local4 = GetUnitPos(local1.MINT)
  SetUnitPos(0, local2 + 0.25, local3, local4 + 0.3)
  SetUnitDir(0, 3)
  SetUnitDir(local1.MINT, 1)
  SetUnitDir(local1.DNA, 1)
  SetUnitAlpha(local1.DNA, 0, 0)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MINT)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(1)
  WaitTime(0.5)
  local1.ITEM_TYPE = 18
  local1.INDEX = 32
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(3)
    WaitTime(0.5)
    SubItem(22, 23, 1)
    SetMes(2)
    WaitTime(0.5)
    OnGameFlag(696)
  else
    OnGameFlag(85)
    SetMes(0)
    WaitTime(0.5)
  end
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.DNA)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(3)
  UnloadUnit(local1.MINT)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
