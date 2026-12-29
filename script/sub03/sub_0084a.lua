local local1 = false
if GetChrType(1) ~= -1 and GetJob(1) == 11 and GetTrustLv(1) >= 3 and IsBestOfFreind(1, 1) == false or GetChrType(2) ~= -1 and GetJob(2) == 11 and GetTrustLv(2) >= 3 and IsBestOfFreind(2, 1) == false then
  local1 = true
end
if CheckGameFlag(1753) == true and CheckGameFlag(1755) == false then
  OffGameFlag(1752)
  OffGameFlag(1754)
  OffGameFlag(1756)
  OnGameFlag(1755)
end
if CheckGameFlag(1755) == true then
  if GetQuestID() ~= -1 and GetQuestID() ~= 84 then
    ChangeScript("/script/sub03/sub_0084d.lbn")
    return
  elseif CheckGameFlag(1754) == true and CheckGameFlag(1752) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0084b.lbn")
    return
  elseif CheckGameFlag(1751) == true and CheckGameFlag(1752) == false and local1 == false then
    ChangeScript("/script/sub03/sub_0084b.lbn")
    return
  elseif CheckGameFlag(1752) == true and IsAllNoClassChangeCheck() == false then
    ChangeScript("/script/sub03/sub_0084d.lbn")
    return
  elseif CheckGameFlag(1756) == true then
    if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
      ChangeScript("/script/sub03/sub_0084k.lbn")
      return
    else
      ChangeScript("/script/sub03/sub_0084d.lbn")
      return
    end
  elseif CheckGameFlag(1751) == true and CheckGameFlag(1752) == true then
    ChangeScript("/script/sub03/sub_0084d.lbn")
    return
  elseif local1 == true then
    ChangeScript("/script/sub03/sub_0084i.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0084b.lbn")
    return
  end
elseif CheckGameFlag(1753) == true then
  ChangeScript("/script/sub03/sub_0084b.lbn")
  return
elseif GetQuestID() ~= -1 and GetQuestID() ~= 84 then
  ChangeScript("/script/sub03/sub_0084d.lbn")
  return
elseif CheckGameFlag(1754) == true and CheckGameFlag(1752) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0084f.lbn")
  return
elseif CheckGameFlag(1751) == true and CheckGameFlag(1752) == false and local1 == false then
  ChangeScript("/script/sub03/sub_0084f.lbn")
  return
elseif CheckGameFlag(1752) == true and IsAllNoClassChangeCheck() == false then
  ChangeScript("/script/sub03/sub_0084d.lbn")
  return
elseif CheckGameFlag(1756) == true then
  if GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
    ChangeScript("/script/sub03/sub_0084c.lbn")
    return
  else
    ChangeScript("/script/sub03/sub_0084d.lbn")
    return
  end
elseif CheckGameFlag(1751) == true and CheckGameFlag(1752) == true then
  ChangeScript("/script/sub03/sub_0084d.lbn")
  return
elseif GetGameProgress() >= 800 and local1 == true then
  ChangeScript("/script/sub03/sub_0084e.lbn")
  return
else
  ChangeScript("/script/sub03/sub_0084f.lbn")
  return
end
