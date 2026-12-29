local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = 4.8
MapInfo.Camera.X1 = -4.95
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 4.9,
  X1 = -5,
  Y1 = 2,
  Z1 = 4.7,
  Action = 0,
  MapType = 21,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.9,
  Y0 = -2,
  Z0 = 5,
  X1 = -4.7,
  Y1 = 2,
  Z1 = 15,
  Action = 0,
  MapType = 21,
  MapNo = 7,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(142) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2106.lbn",
    X = -7.50952,
    Y = 0.0078,
    Z = 8.20996
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -13.9,
  Y = 0.0078,
  Z = 12.2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -12.5,
  Y = 0.0078,
  Z = 9.3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.6,
  Y = 0.0078,
  Z = 12.4
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.3,
  Y = 0.0078,
  Z = 7.6
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.5,
  Y = 0.0078,
  Z = 8.6
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = -10.06,
    EfcPosY = 0.38,
    EfcPosZ = 6.69,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -6.72,
    EfcPosY = 0.38,
    EfcPosZ = 10,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
